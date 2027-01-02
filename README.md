# Control — Tab5 development platform

Control is a self-contained, extensible foundation for building original software on the M5Stack Tab5. It provides working native firmware, reusable services, a ready-to-use touchscreen interface, a hardware-aware engineering reference and a verified firmware image. It can be the complete application, a subsystem inside a larger application, or the starting source tree for a new operating environment.

The operating environment grows one validated capability at a time. Once a capability is dependable, treat it as a reusable facility with documented inputs, outputs, ownership and failure behavior; direct the next development effort toward the new capability. The built-in dashboard is a reference consumer of the services, not a requirement for a new product. Replace its presentation at source level when building a custom interface.

## Start here

| Goal | Document |
| --- | --- |
| Boot a development session | [Master boot prompt](MASTER_BOOT_PROMPT.md) |
| Understand the shipped baseline and evidence | [Status](STATUS.md) |
| Navigate all knowledge and source | [Index](INDEX.md) |
| Use or extend the platform | [Developer guide](docs/DEVELOPER_GUIDE.md), [integration guide](docs/INTEGRATION.md) |
| Understand hardware and boot | [Hardware](docs/HARDWARE.md), [startup and recovery](docs/STARTUP.md) |
| Use Bluetooth input and routing | [Input service](docs/INPUT.md) |
| Reuse charging, battery and persistence | [Power](docs/POWER.md), [settings and diagnostics](docs/STATE.md) |
| Build, verify and flash | [Build and delivery](docs/BUILD.md), [firmware release](firmware/ble-switch/releases/README.md) |
| Explore the design space | [Knowledge inventory](INVENTORY.md), [catalog index](inventory/INDEX.md) |

## Platform included

- ESP32-P4 application with the ESP32-C6 Bluetooth controller over ESP-Hosted.
- BLE keyboard/mouse input discovery and decoding, authorized composite HID output to two host slots, local input, multi-selection, link diagnostics and control.
- LVGL dashboard with pairing, route controls, status, Settings, battery/charging/current readout and power history.
- Shared board power initialization, SD-backed preferences, internal bond storage, native configuration, bounded event logging and JSON export.
- Portable C HID/routing core, unit tests and a pinned ESP-IDF dependency manifest and lock.
- 2,143 indexed technical and design records, plus focused platform engineering guides.

The provided [firmware images](firmware/ble-switch/releases/README.md) are one compiled baseline expressed as merged and app-only images for different flash layouts. The build and portable tests are verified; this is an engineering platform, not a certification of every feature or Tab5 variant. In particular, concurrent four-link radio operation, current measurement, storage and full recovery require target-specific validation.

No network service, companion app or particular desktop architecture is required for the core platform. No credentials or pairing data are included.

For cross-repository orientation, use the [local ecosystem grid seed](grid/README.md). It complements local project authority and boot instructions; it is not an execution grant.
