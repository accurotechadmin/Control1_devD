#include "settings.h"
#include "bsp/m5stack_tab5.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>
#include <errno.h>
#include <unistd.h>
#ifndef BSP_SD_MOUNT_POINT
#define BSP_SD_MOUNT_POINT "/sdcard"
#endif
#define SET_DIR BSP_SD_MOUNT_POINT "/set"
#define SET_FILE SET_DIR "/control.cfg"
#define SET_TMP SET_DIR "/control.tmp"
#define SET_BAK SET_DIR "/control.bak"
const char *const option_names[OPT_COUNT]={"Brightness (%)","Default destinations (mask)","Bluetooth enabled (0/1)","Reconnect keyboard (0/1)","Reconnect mouse (0/1)","Start with inputs paused (0/1)","Scan duration (seconds)","Pairing window (seconds)","Reconnect base delay (seconds)","Advertising interval (ms)","Input connection interval (ms)","Notification pacing (ms)"};
const unsigned option_min[OPT_COUNT]={20,1,0,0,0,0,5,30,3,100,30,10};
const unsigned option_max[OPT_COUNT]={100,7,1,1,1,1,30,120,20,500,100,40};
const unsigned option_step[OPT_COUNT]={10,1,1,1,1,1,5,15,1,50,10,5};
static const unsigned defaults[OPT_COUNT]={100,1,1,1,1,0,10,90,5,150,50,10};
unsigned options[OPT_COUNT];
static SemaphoreHandle_t sd_lock;
static QueueHandle_t pending;
static bool found;
void settings_reset_defaults(void) { memcpy(options,defaults,sizeof defaults); }
esp_err_t settings_charge_enable(void) {
    /* Tab5 IP2326 CHG_EN = second PI4IOE5V6408 (0x44), bit 7, active high.
       Use BSP's shared expander to preserve radio and USB output states. */
    esp_io_expander_handle_t io=bsp_io_expander1_init();
    if(!io) return ESP_FAIL;
    /* PI4IOE5V6408 OUT_H_IM (0x07) must be cleared for P7 to drive.
       The generic output-mode API is not supported by every driver version.
       Preserve all other pins, especially the C6 power and USB controls. */
    esp_err_t e=esp_io_expander_set_dir(io,IO_EXPANDER_PIN_NUM_7,IO_EXPANDER_OUTPUT);
    if(e==ESP_OK) e=esp_io_expander_set_level(io,IO_EXPANDER_PIN_NUM_7,1);
    if(e!=ESP_OK) return e;
    i2c_master_dev_handle_t dev=NULL;
    i2c_device_config_t cfg={.dev_addr_length=I2C_ADDR_BIT_LEN_7,.device_address=0x44,.scl_speed_hz=100000};
    e=i2c_master_bus_add_device(bsp_i2c_get_handle(),&cfg,&dev);
    if(e!=ESP_OK) return e;
    uint8_t reg=0x07, value=0;
    e=i2c_master_transmit_receive(dev,&reg,1,&value,1,100);
    if(e==ESP_OK) {
        uint8_t data[]={0x07,(uint8_t)(value & ~0x80u)};
        e=i2c_master_transmit(dev,data,sizeof data,100);
    }
    uint8_t dir=0, out=0, hiz=0;
    reg=0x03;
    if(e==ESP_OK) e=i2c_master_transmit_receive(dev,&reg,1,&dir,1,100);
    reg=0x05;
    if(e==ESP_OK) e=i2c_master_transmit_receive(dev,&reg,1,&out,1,100);
    reg=0x07;
    if(e==ESP_OK) e=i2c_master_transmit_receive(dev,&reg,1,&hiz,1,100);
    i2c_master_bus_rm_device(dev);
    ESP_LOGI("control_power","CHG_EN readback dir=%02x out=%02x high_z=%02x err=%s",dir,out,hiz,esp_err_to_name(e));
    if(e==ESP_OK && (!(dir&0x80) || !(out&0x80) || (hiz&0x80))) return ESP_FAIL;
    return e;
}
esp_err_t settings_sd_acquire(void) {
    if(!sd_lock || xSemaphoreTake(sd_lock,pdMS_TO_TICKS(5000))!=pdTRUE) return ESP_ERR_TIMEOUT;
    esp_err_t e=bsp_sdcard_mount();
    if(e!=ESP_OK) xSemaphoreGive(sd_lock);
    return e;
}
void settings_sd_release(void) { bsp_sdcard_unmount(); xSemaphoreGive(sd_lock); }
static bool read_file(const char *path) {
    FILE *f=fopen(path,"r"); if(!f) return false;
    unsigned version,v[OPT_COUNT]; bool ok=fscanf(f,"CONTROL %u",&version)==1 && version==1;
    for(unsigned i=0;ok && i<OPT_COUNT;i++) ok=fscanf(f,"%u",&v[i])==1 && v[i]>=option_min[i] && v[i]<=option_max[i];
    fclose(f); if(ok) memcpy(options,v,sizeof v); return ok;
}
static bool write_values(const unsigned *v) {
    if(settings_sd_acquire()!=ESP_OK) return false;
    bool ok=false;
    if(mkdir(SET_DIR,0775)!=0 && errno!=EEXIST) goto done;
    FILE *f=fopen(SET_TMP,"w"); if(!f) goto done;
    fprintf(f,"CONTROL 1\n"); for(unsigned i=0;i<OPT_COUNT;i++) fprintf(f,"%u\n",v[i]);
    ok=fflush(f)==0 && !ferror(f); if(fclose(f)!=0) ok=false;
    if(ok) {
        remove(SET_BAK);
        bool had=rename(SET_FILE,SET_BAK)==0;
        ok=rename(SET_TMP,SET_FILE)==0;
        if(!ok && had) rename(SET_BAK,SET_FILE);
        if(ok) remove(SET_BAK);
    }
    if(!ok) remove(SET_TMP);
done:
    settings_sd_release(); return ok;
}
static void writer(void *unused) {
    (void)unused; unsigned v[OPT_COUNT];
    while(xQueueReceive(pending,v,portMAX_DELAY)==pdTRUE) {
        vTaskDelay(pdMS_TO_TICKS(500));
        while(xQueueReceive(pending,v,0)==pdTRUE) {}
        ESP_LOGI("control_settings","SD route save: %s",write_values(v)?"OK":"failed / card absent");
    }
}
void settings_init(void) {
    settings_reset_defaults(); sd_lock=xSemaphoreCreateMutex();
    if(settings_sd_acquire()==ESP_OK) {
        struct stat st; found=stat(SET_FILE,&st)==0 || stat(SET_BAK,&st)==0;
        if(!read_file(SET_FILE)) read_file(SET_BAK);
        settings_sd_release();
    }
    pending=xQueueCreate(1,sizeof options);
    if(pending && xTaskCreate(writer,"settings_save",4096,NULL,3,NULL)!=pdPASS) { vQueueDelete(pending); pending=NULL; }
}
bool settings_found(void) { return found; }
bool settings_save(void) { return write_values(options); }
void settings_save_route(unsigned route) {
    options[OPT_ROUTE]=route;
    if(pending) xQueueOverwrite(pending,options);
}
static bool clear_tree(const char *path,unsigned depth) {
    if(depth>6) return false;
    DIR *d=opendir(path); if(!d) return errno==ENOENT;
    bool ok=true; struct dirent *ent;
    while((ent=readdir(d))) {
        if(!strcmp(ent->d_name,".") || !strcmp(ent->d_name,"..")) continue;
        char child[512]; int n=snprintf(child,sizeof child,"%s/%s",path,ent->d_name);
        if(n<0 || n>=sizeof child) { ok=false; continue; }
        struct stat st;
        if(stat(child,&st)!=0) { ok=false; continue; }
        if(S_ISDIR(st.st_mode)) { if(!clear_tree(child,depth+1) || rmdir(child)!=0) ok=false; }
        else if(unlink(child)!=0) ok=false;
    }
    closedir(d); return ok;
}
bool settings_clear(void) {
    if(settings_sd_acquire()!=ESP_OK) return false;
    bool ok=clear_tree(SET_DIR,0);
    settings_sd_release();
    if(!ok) return false;
    /* Clear app preferences immediately; mark bond store to clear before HCI sync. */
    if(nvs_flash_init()!=ESP_OK) return false;
    nvs_handle_t h;
    if(nvs_open("control",NVS_READWRITE,&h)!=ESP_OK) return false;
    esp_err_t e=nvs_erase_all(h);
    if(e==ESP_OK) e=nvs_set_u8(h,"clear_bonds",1);
    if(e==ESP_OK) e=nvs_commit(h);
    nvs_close(h);
    if(e==ESP_OK) settings_reset_defaults();
    return e==ESP_OK;
}
bool settings_clear_bonds_pending(void) {
    nvs_handle_t h; uint8_t flag=0;
    if(nvs_open("control",NVS_READONLY,&h)==ESP_OK) { nvs_get_u8(h,"clear_bonds",&flag); nvs_close(h); }
    return flag!=0;
}
