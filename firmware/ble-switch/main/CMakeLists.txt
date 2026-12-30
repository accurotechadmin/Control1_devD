idf_component_register(
    SRCS "main.c" "settings.c" "battery.c" "power_history.c" "ble.c" "central.c" "hids.c" "ui.c" "system_log.c" "../core/hid.c" "../core/router.c"
    INCLUDE_DIRS "." "../core"
    REQUIRES esp_timer esp_app_format bt nvs_flash esp_hosted m5stack_tab5 lvgl)
