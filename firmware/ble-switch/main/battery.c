#include "battery.h"
#include "power_history.h"
#include "bsp/m5stack_tab5.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdatomic.h>
#include <stdint.h>

/* Packed snapshot for the UI. Unknown readings remain invalid. */
static _Atomic unsigned sample;
static _Atomic int current_ma;
static const char *TAG="control_power";
static unsigned estimate(unsigned mv) {
    /* Approximate 2S pack voltage, not a fuel gauge. */
    static const unsigned v[]={6600,7000,7200,7360,7480,7600,7720,7840,7970,8100,8200};
    if(mv<=v[0]) return 0;
    for(unsigned i=1;i<sizeof v/sizeof v[0];i++)
        if(mv<=v[i]) return (i-1)*10+(mv-v[i-1])*10/(v[i]-v[i-1]);
    return 100;
}
static esp_err_t read_reg(i2c_master_dev_handle_t dev,uint8_t reg,uint16_t *value) {
    uint8_t b[2];
    esp_err_t e=i2c_master_transmit_receive(dev,&reg,1,b,2,100);
    if(e==ESP_OK) *value=((uint16_t)b[0]<<8)|b[1];
    return e;
}
static void monitor(void *unused) {
    (void)unused;
    i2c_master_dev_handle_t dev=NULL;
    i2c_device_config_t cfg={.dev_addr_length=I2C_ADDR_BIT_LEN_7,.device_address=0x41,.scl_speed_hz=100000};
    i2c_master_dev_handle_t expander=NULL;
    unsigned count=0;
    for(;;) {
        if(!dev) {
            esp_err_t e=bsp_i2c_init();
            if(e==ESP_OK) e=i2c_master_bus_add_device(bsp_i2c_get_handle(),&cfg,&dev);
            if(e!=ESP_OK) {
                ESP_LOGW(TAG,"INA226 setup: %s",esp_err_to_name(e));
                vTaskDelay(pdMS_TO_TICKS(3000)); continue;
            }
        }
        uint16_t config=0, bus=0, shunt=0;
        esp_err_t ec=read_reg(dev,0,&config);
        /* Restore continuous shunt + bus conversions if in shutdown mode. */
        if(ec==ESP_OK && (config&7)==0) {
            uint16_t next=(config&~7u)|7u;
            uint8_t w[]={0,(uint8_t)(next>>8),(uint8_t)next};
            ec=i2c_master_transmit(dev,w,sizeof w,100);
            if(ec==ESP_OK) ESP_LOGI(TAG,"INA226 continuous conversion enabled");
        }
        esp_err_t ev=read_reg(dev,2,&bus);
        esp_err_t ei=read_reg(dev,1,&shunt);
        unsigned p=0;
        unsigned mv=(unsigned)bus*5/4;
        int raw=(int16_t)shunt;
        /* Tab5 polarity and 5 mOhm calibration follow M5Unified. */
        int ma=-raw/2;
        atomic_store(&current_ma,ma);
        if(ei==ESP_OK && ec==ESP_OK) {
            p|=1u<<25;
            if(ma>10) p|=1u<<26;
        }
        if(ev==ESP_OK && ec==ESP_OK && mv>0 && mv<=20000)
            p|=(1u<<24)|(estimate(mv)<<16)|mv;
        if(count++%5==0 || ev!=ESP_OK || ei!=ESP_OK)
            ESP_LOGI(TAG,"INA226 config=%04x bus_raw=%04x mv=%u shunt_raw=%d battery_mA=%d errors=%s/%s/%s",
                config,bus,mv,raw,ma,esp_err_to_name(ec),esp_err_to_name(ev),esp_err_to_name(ei));
        if(count%5==0) {
            if(!expander) {
                i2c_device_config_t ecfg={.dev_addr_length=I2C_ADDR_BIT_LEN_7,.device_address=0x44,.scl_speed_hz=100000};
                i2c_master_bus_add_device(bsp_i2c_get_handle(),&ecfg,&expander);
            }
            if(expander) {
                uint8_t regs[]={0x03,0x05,0x07,0x0f}, vals[4]={0};
                esp_err_t e=ESP_OK;
                for(unsigned i=0;i<4 && e==ESP_OK;i++)
                    e=i2c_master_transmit_receive(expander,&regs[i],1,&vals[i],1,100);
                ESP_LOGI(TAG,"CHG_EN dir=%02x out=%02x high_z=%02x input=%02x read=%s",
                    vals[0],vals[1],vals[2],vals[3],esp_err_to_name(e));
            }
        }
        atomic_store(&sample,p);
        power_history_sample(battery_status());
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}
void battery_start(void) {
    power_history_init();
    if(xTaskCreate(monitor,"battery_monitor",3072,NULL,2,NULL)!=pdPASS)
        ESP_LOGW(TAG,"Monitor task unavailable");
}
battery_status_t battery_status(void) {
    unsigned p=atomic_load(&sample);
    return (battery_status_t){.valid=(p&(1u<<24))!=0,.percent_valid=(p&(1u<<24))!=0 && (p&0xffff)>=6000 && (p&0xffff)<=8400,.charge_known=(p&(1u<<25))!=0,.charging=(p&(1u<<26))!=0,.mv=p&0xffff,.percent=(p>>16)&0x7f,.current_ma=atomic_load(&current_ma)};
}
