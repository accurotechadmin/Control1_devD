#include "system_log.h"
#include "settings.h"
#include "bsp/m5stack_tab5.h"
#include "esp_timer.h"
#include "esp_app_desc.h"
#include "esp_heap_caps.h"
#include "esp_random.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
#define LOG_CAPACITY 192
#ifndef BSP_SD_MOUNT_POINT
#define BSP_SD_MOUNT_POINT "/sdcard"
#endif
typedef struct { uint32_t seq; uint64_t ms; char level[8],component[16],message[112]; } entry_t;
static entry_t *ring;
static unsigned next,count,dropped;
static uint32_t sequence;
static SemaphoreHandle_t lock;
static bool exporting;
static char result[160]="No export yet. Insert a FAT-formatted microSD card.";
static bool take(void) { return lock && ring && xSemaphoreTake(lock,portMAX_DELAY)==pdTRUE; }
static void give(void) { xSemaphoreGive(lock); }
void system_log_init(void) {
    if(lock) return;
    ring=heap_caps_calloc(LOG_CAPACITY,sizeof *ring,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
    if(!ring) { snprintf(result,sizeof result,"Log disabled: insufficient PSRAM"); return; }
    SemaphoreHandle_t m=xSemaphoreCreateMutex();
    if(!m) { free(ring); ring=NULL; snprintf(result,sizeof result,"Log disabled: mutex unavailable"); return; }
    lock=m;
    system_log_add("INFO","System","Application boot (logger initialized)");
}
void system_log_add(const char *level,const char *component,const char *fmt,...) {
    if(!lock || !ring) return;
    entry_t e={0}; e.ms=(uint64_t)esp_timer_get_time()/1000;
    snprintf(e.level,sizeof e.level,"%s",level); snprintf(e.component,sizeof e.component,"%s",component);
    va_list ap; va_start(ap,fmt); vsnprintf(e.message,sizeof e.message,fmt,ap); va_end(ap);
    if(!take()) return;
    e.seq=++sequence; ring[next]=e; next=(next+1)%LOG_CAPACITY;
    if(count<LOG_CAPACITY) count++; else dropped++;
    give();
}
void system_log_clear(void) {
    if(!take()) return;
    count=next=dropped=0; give();
    system_log_add("INFO","System","Log cleared by user");
}
void system_log_text(char *out,size_t len) {
    if(!len) return;
    if(!take()) { snprintf(out,len,"%s","System log unavailable"); return; }
    size_t pos=0;
    int n=snprintf(out,len,"Events retained: %u / %u   Overwritten: %u\n",count,LOG_CAPACITY,dropped);
    if(n<0 || (size_t)n>=len) { give(); return; } pos=(size_t)n;
    unsigned show=count<12?count:12;
    for(unsigned j=0;j<show;j++) {
        const entry_t *e=&ring[(next+LOG_CAPACITY-1-j)%LOG_CAPACITY];
        n=snprintf(out+pos,len-pos,"\n%llu.%03llu s  %s  %s\n%s\n",
            (unsigned long long)(e->ms/1000),(unsigned long long)(e->ms%1000),e->level,e->component,e->message);
        if(n<0 || (size_t)n>=len-pos) break;
        pos+=(size_t)n;
    } give();
}
static void json_string(FILE *f,const char *s) {
    fputc('"',f);
    for(const unsigned char *p=(const unsigned char *)s;*p;p++) {
        if(*p=='"' || *p=='\\') { fputc('\\',f); fputc(*p,f); }
        else if(*p<32 || *p>126) fprintf(f,"\\u%04x",(unsigned)*p);
        else fputc(*p,f);
    }
    fputc('"',f);
}
static void export_task(void *unused) {
    (void)unused;
    entry_t *copy=heap_caps_malloc(LOG_CAPACITY*sizeof *ring,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
    char message[160]="Export failed: not enough memory"; char path[96]={0},tmp[104]={0};
    if(!copy) goto done;
    if(!take()) goto done;
    unsigned n=count,lost=dropped;
    for(unsigned i=0;i<n;i++) copy[i]=ring[(next+LOG_CAPACITY-count+i)%LOG_CAPACITY];
    give();
    esp_err_t err=settings_sd_acquire();
    if(err!=ESP_OK) { snprintf(message,sizeof message,"SD mount failed: %s. Check card and format.",esp_err_to_name(err)); goto done; }
    bool wrote=false;
    struct stat st;
    for(unsigned attempt=0;attempt<8;attempt++) {
        snprintf(path,sizeof path,BSP_SD_MOUNT_POINT "/control-%08lx.json",(unsigned long)esp_random());
        if(stat(path,&st)!=0 && errno==ENOENT) { snprintf(tmp,sizeof tmp,"%s.tmp",path); if(stat(tmp,&st)!=0 && errno==ENOENT) break; }
        path[0]=0;
    }
    if(!path[0]) { snprintf(message,sizeof message,"Could not allocate a new log filename"); goto unmount; }
    FILE *f=fopen(tmp,"w");
    if(!f) { snprintf(message,sizeof message,"SD file open failed (errno %d)",errno); goto unmount; }
    fprintf(f,"{\"schema\":\"control-tab5.system-log\",\"version\":1,\"firmware\":");
    json_string(f,esp_app_get_description()->version);
    fprintf(f,",\"uptime_ms\":%llu,\"retained\":%u,\"overwritten\":%u,\"events\":[",
        (unsigned long long)(esp_timer_get_time()/1000),n,lost);
    for(unsigned i=0;i<n;i++) {
        entry_t *e=&copy[i]; fprintf(f,"%s{\"seq\":%lu,\"uptime_ms\":%llu,\"level\":",i?",":"",(unsigned long)e->seq,(unsigned long long)e->ms);
        json_string(f,e->level); fprintf(f,",\"component\":"); json_string(f,e->component);
        fprintf(f,",\"message\":"); json_string(f,e->message); fputc('}',f);
    }
    fprintf(f,"]}\n"); bool ok=!ferror(f);
    if(fflush(f)!=0) ok=false;
    if(fclose(f)!=0) ok=false;
    if(ok && rename(tmp,path)==0) { wrote=true; snprintf(message,sizeof message,"Saved %u events: %s",n,path); }
    else { remove(tmp); snprintf(message,sizeof message,"SD write/rename failed. Check free space and card."); }
unmount:
    settings_sd_release();
    (void)wrote;
done:
    free(copy); system_log_add("INFO","SD","%s",message);
    if(take()) { snprintf(result,sizeof result,"%s",message); exporting=false; give(); }
    vTaskDelete(NULL);
}
void system_log_export(void) {
    if(!take()) return;
    if(exporting) { give(); return; }
    exporting=true; snprintf(result,sizeof result,"Exporting log... keep card inserted."); give();
    if(xTaskCreate(export_task,"log_export",6144,NULL,4,NULL)!=pdPASS) {
        if(!take()) return;
        exporting=false; snprintf(result,sizeof result,"Cannot start export task"); give();
    }
}
void system_log_export_status(char *out,size_t len) {
    if(!take()) { snprintf(out,len,"Log unavailable or starting"); return; }
    snprintf(out,len,"%s",result); give();
}
