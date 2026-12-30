# Architecture and ownership

Control is a native C ESP-IDF application running FreeRTOS on ESP32-P4. It is not a general-purpose process kernel. The services form reusable source-level facilities; a larger application can compose them without adopting a particular UI architecture.

```mermaid
flowchart TD
    A["Board and BSP providers"] --> P["Power / settings / display"]
    A --> C["C6 + ESP-Hosted SDIO"]
    C --> N["P4 NimBLE host"]
    N --> H["HID client + report decoding"]
    H --> R["Portable route core"]
    R --> L["Local report queue"]
    R --> Q["Per-host HID queues"]
    Q --> N
    P --> U["Reference dashboard or custom UI"]
    L --> U
    U --> N
    N --> S["Snapshot and event log"]
    S --> U
```

| Module | Ownership and boundaries |
| --- | --- |
| `main/main.c` | Single boot composition; starts settings, display, logger, power monitor and radio in order. |
| `main/ui.c` | Owns the reference LVGL screen, local pointer/key adapter, user intent and display locks. No independent BLE lifecycle. |
| `main/ble.c` | Single NimBLE host task; discovery, peer identity, security, connection lifecycle, commands, local queue and per-host delivery. |
| `main/central.c` / `hids.c` | HID GATT client/service discovery and composite output service; keep GATT work under BLE owner. |
| `core/hid.c` / `router.c` | Portable bounded descriptor parsing, normalized events, masks and neutral transition logic; no SDK dependencies. |
| `main/settings.c` | Option validation, SD mount serialization, preference writes and explicit clear; shared charger enable. |
| `main/battery.c` / `power_history.c` | INA226 sampling task, status snapshot, bounded NVS history. |
| `main/system_log.c` | Volatile event ring and asynchronous SD export. |

All C headers live beside their modules. Build registration is in `main/CMakeLists.txt`, with project parameters in `sdkconfig.defaults`, `partitions.csv`, dependency manifest and lock.

### Tasks and communication

The application task executes startup; LVGL uses the BSP display lock and periodic UI timer; the BLE host alone handles radio commands; a battery task samples every three seconds; an SD writer coalesces preference updates; export creates a separate task. Commands are asynchronous, snapshots are copied and local input is consumed from a bounded queue. The BLE service is not reentrant and has no general runtime start/stop API. Do not issue duplicate starts or directly manipulate its peer state from a UI task.

The shared internal I2C bus and expanders belong to the BSP; settings and diagnostics coordinate SD use through a mutex. Keep optional work out of constrained startup and avoid holding display locks across blocking I/O. Allocate sizable buffers in appropriate PSRAM blocks; DMA, cache alignment and internal heap requirements must remain explicit. See [startup](STARTUP.md).

### Building onward

Use the header interfaces rather than importing private static state; extract a component boundary when a real new consumer requires it. Give new facilities well-defined commands, readiness, ownership, failure semantics and tests. An integrated firmware image remains a single application until a deliberate, validated isolation architecture is built.
