# Control firmware

This is the single native ESP32-P4 firmware project included in the platform. It provides the Control dashboard, input routing, BLE peer management, settings, power monitoring/history and diagnostic export. Its code is structured to keep portable mechanisms separate from board/SDK facilities and presentation.

| Source | Responsibility |
| --- | --- |
| core/hid.*, core/router.* | Portable descriptor/report parser and route logic |
| main/ble.*, central.*, hids.* | Hosted BLE lifecycle, authorized input and output, queues |
| main/ui.c, main/main.c | Reference presentation and application composition |
| main/settings.*, battery.*, power_history.* | Shared preferences, charger, monitoring and history |
| main/system_log.* | Volatile event diagnostics and SD export |
| tests/ | Portable C regression checks |
| sdkconfig.defaults, partitions.csv, main/idf_component.yml, dependencies.lock | Pinned build contract |

Read [integration](../../docs/INTEGRATION.md) to replace or extend the dashboard; [input](../../docs/INPUT.md), [power](../../docs/POWER.md) and [state](../../docs/STATE.md) describe module contracts. [Build](../../docs/BUILD.md) specifies the SDK, tests and artifact procedure. The [release](releases/README.md) links one compiled firmware in two layout forms; full hardware qualification remains open.

```sh
bash tests/run.sh
```
