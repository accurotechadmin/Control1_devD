#include "power_history.h"
#include "esp_app_desc.h"
#include "esp_timer.h"
#include "esp_log.h"
#include "nvs.h"
#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define HISTORY_COUNT 48
#define HISTORY_VERSION 1
typedef struct {
    uint32_t boot, uptime_s, mv;
    int32_t ma;
} reading_t;
typedef struct {
    uint32_t version, boots, count, next, samples, min_mv, max_mv;
    int32_t min_ma, max_ma;
    uint8_t image[32];
    reading_t readings[HISTORY_COUNT];
} history_t;
static history_t hist;
static SemaphoreHandle_t lock;
static _Atomic bool reset_requested;
static bool available;
static int64_t last_record_us;
static const char *TAG="power_history";

static void persist(void) {
    if(!available) return;
    nvs_handle_t h;
    esp_err_t e=nvs_open("powerhist",NVS_READWRITE,&h);
    if(e==ESP_OK) {
        e=nvs_set_blob(h,"history",&hist,sizeof hist);
        if(e==ESP_OK) e=nvs_commit(h);
        nvs_close(h);
    }
    if(e!=ESP_OK) ESP_LOGW(TAG,"History save failed: %s",esp_err_to_name(e));
}
static void defaults(void) {
    memset(&hist,0,sizeof hist);
    hist.version=HISTORY_VERSION;
    memcpy(hist.image,esp_app_get_description()->app_elf_sha256,sizeof hist.image);
}
void power_history_init(void) {
    lock=xSemaphoreCreateMutex();
    if(!lock) return;
    available=nvs_flash_init()==ESP_OK;
    defaults();
    if(available) {
        nvs_handle_t h;
        if(nvs_open("powerhist",NVS_READONLY,&h)==ESP_OK) {
            history_t saved; size_t len=sizeof saved;
            if(nvs_get_blob(h,"history",&saved,&len)==ESP_OK && len==sizeof saved &&
               saved.version==HISTORY_VERSION && saved.count<=HISTORY_COUNT &&
               saved.next<HISTORY_COUNT && !memcmp(saved.image,hist.image,sizeof hist.image))
                hist=saved;
            nvs_close(h);
        }
    }
    hist.boots++;
    last_record_us=-1;
    persist();
}
void power_history_request_reset(void) { atomic_store(&reset_requested,true); }
/* Called only by the battery task. Save at most once per hour plus boot/reset. */
void power_history_sample(battery_status_t s) {
    if(!lock) return;
    int64_t now=esp_timer_get_time();
    bool reset=atomic_exchange(&reset_requested,false);
    if(!reset && (!s.valid || !s.charge_known)) return;
    xSemaphoreTake(lock,portMAX_DELAY);
    if(reset) { uint32_t boots=hist.boots; defaults(); hist.boots=boots; last_record_us=-1; }
    if(s.valid && s.charge_known) {
        if(!hist.samples || s.mv<hist.min_mv) hist.min_mv=s.mv;
        if(!hist.samples || s.mv>hist.max_mv) hist.max_mv=s.mv;
        if(!hist.samples || s.current_ma<hist.min_ma) hist.min_ma=s.current_ma;
        if(!hist.samples || s.current_ma>hist.max_ma) hist.max_ma=s.current_ma;
        if(hist.samples<UINT32_MAX) hist.samples++;
    }
    if(s.valid && s.charge_known && (last_record_us<0 || now-last_record_us>=3600000000LL)) {
        hist.readings[hist.next]=(reading_t){hist.boots,(uint32_t)(now/1000000),s.mv,s.current_ma};
        hist.next=(hist.next+1)%HISTORY_COUNT;
        if(hist.count<HISTORY_COUNT) hist.count++;
        last_record_us=now;
        persist();
    } else if(reset) persist();
    xSemaphoreGive(lock);
}
void power_history_format(char *out,size_t size) {
    if(!out || !size) return;
    if(!lock) { snprintf(out,size,"Power history unavailable"); return; }
    xSemaphoreTake(lock,portMAX_DELAY);
    size_t used=0;
    int n=snprintf(out,size,"Since firmware change / reset\nBoots: %u | Samples: %u\n",
                   (unsigned)hist.boots,(unsigned)hist.samples);
    if(n>0) used=(size_t)n<size?(size_t)n:size-1;
    if(hist.samples && used<size-1) {
        n=snprintf(out+used,size-used,"Voltage min/max: %u / %u mV\nCurrent min/max: %d / %d mA\n",
            (unsigned)hist.min_mv,(unsigned)hist.max_mv,(int)hist.min_ma,(int)hist.max_ma);
        if(n>0) used+=(size_t)n<size-used?(size_t)n:size-used-1;
    }
    if(used<size-1) {
        n=snprintf(out+used,size-used,"Recent hourly / boot readings (%u stored)\n",(unsigned)hist.count);
        if(n>0) used+=(size_t)n<size-used?(size_t)n:size-used-1;
    }
    for(unsigned i=0;i<hist.count && used<size-1;i++) {
        reading_t r=hist.readings[(hist.next+HISTORY_COUNT-1-i)%HISTORY_COUNT];
        n=snprintf(out+used,size-used,"Boot %u +%us: %u mV, %d mA\n",
            (unsigned)r.boot,(unsigned)r.uptime_s,(unsigned)r.mv,(int)r.ma);
        if(n>0) used+=(size_t)n<size-used?(size_t)n:size-used-1;
    }
    xSemaphoreGive(lock);
}
