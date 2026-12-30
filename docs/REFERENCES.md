# Technical reference routes

Use version-matched manufacturer or primary-source documentation; the installed board and firmware govern applicability. Links provide research starting points, not guaranteed runtime support.

| Topic | Source |
| --- | --- |
| Tab5 model, schematic and pinout | [M5Stack Tab5](https://docs.m5stack.com/en/core/Tab5), [M5Tab5 user demo](https://github.com/m5stack/M5Tab5-UserDemo); see [specification profile](TAB5_SPECIFICATIONS.md) for the supplied snapshot and source discrepancies |
| SDK and P4 target | [ESP-IDF v5.5.7](https://github.com/espressif/esp-idf/tree/v5.5.7), [ESP32-P4 ESP-IDF guide](https://docs.espressif.com/projects/esp-idf/en/v5.5.7/esp32p4/) |
| Board component | [Tab5 BSP 1.3.4](https://components.espressif.com/components/espressif/m5stack_tab5/versions/1.3.4) |
| Hosted transport and compatibility | [ESP-Hosted MCU](https://github.com/espressif/esp-hosted-mcu), [migration guide](https://github.com/espressif/esp-hosted-mcu/blob/main/docs/migration.md), [component 2.12.12](https://components.espressif.com/components/espressif/esp_hosted/versions/2.12.12) |
| P4 hosted cache alignment | [ESP-Hosted issue 219](https://github.com/espressif/esp-hosted-mcu/issues/219) (investigation context; verify actual configuration) |
| C6 connection-memory configuration | [ESP-IDF v5.5.7 C6 controller Kconfig](https://github.com/espressif/esp-idf/blob/v5.5.7/components/bt/controller/esp32c6/Kconfig.in) |
| BLE architecture | [Espressif BLE introduction](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c6/api-guides/ble/get-started/ble-introduction.html), [multi-connection guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c6/api-guides/ble/ble-multiconnection-guide.html) |
| HID specifications | [Bluetooth SIG HOGP](https://www.bluetooth.com/specifications/specs/hid-over-gatt-profile-1-0/), [USB HID usage tables](https://usb.org/document-library/hid-usage-tables-15) |
| LVGL memory implementation | [LVGL v9.2.2](https://github.com/lvgl/lvgl/tree/v9.2.2), [TLSF implementation](https://github.com/lvgl/lvgl/blob/v9.2.2/src/stdlib/builtin/lv_tlsf.c) |
| Power | [INA226 data sheet](https://www.ti.com/product/INA226), [M5Unified](https://github.com/m5stack/M5Unified), Tab5 schematic and the exact PI4IOE driver configuration |
| Flasher and layout | [Espressif esptool](https://docs.espressif.com/projects/esptool/en/latest/esp32p4/), [partition table docs](https://docs.espressif.com/projects/esp-idf/en/v5.5.7/esp32p4/api-guides/partition-tables.html) |

A locked component's source and hash in the released dependency lock establish build inputs; verify upstream API and license before changing it. Related repository guides explain selected behavior, evidence, and testing.
