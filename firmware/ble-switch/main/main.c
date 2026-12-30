#include "ble.h"
#include "settings.h"
#include "battery.h"
#include "system_log.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_heap_caps.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
bool switch_ui_start(void);
static void checkpoint(const char *stage) {
    ESP_LOGI("control_boot","%s: internal free=%u largest=%u, PSRAM free=%u",stage,
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
}
void app_main(void) {
    ESP_LOGI("control_boot","ENTER app_main reset_reason=%d",(int)esp_reset_reason());
    esp_err_t charge=settings_charge_enable();
    ESP_LOGI("control_boot","Battery charge enable: %s",esp_err_to_name(charge));
    settings_init();
    checkpoint("Before display");
    if(!switch_ui_start()) { ESP_LOGE("control_boot","Display startup failed; radio not started"); return; }
    checkpoint("Display initialized");
    /* Let the first frame render before optional logging and radio bring-up. */
    vTaskDelay(pdMS_TO_TICKS(300));
    system_log_init();
    system_log_add("INFO","Boot","Reset reason %d; display initialized",(int)esp_reset_reason());
    checkpoint("Logger initialized");
    charge=settings_charge_enable();
    system_log_add(charge==ESP_OK?"INFO":"WARN","Power","Charge enable %s",esp_err_to_name(charge));
    battery_start();
    switch_ble_start();
    checkpoint("Radio startup returned");
}
