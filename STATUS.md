# Platform baseline and acceptance

The repository contains one integrated native P4 firmware baseline and a verified binary set. The image and source include the Control dashboard, BLE input routing, settings, diagnostics, charging enable, battery telemetry and power history. The original portable core test suite passed on a host C compiler, the supplied application was built with ESP-IDF 5.5.7, and package/merged-image integrity checks were verified. See [release manifest](firmware/ble-switch/releases/README.md).

| Facility | Source/build state | Physical evidence and remaining acceptance |
| --- | --- | --- |
| Tab5 display/touch | BSP and LVGL startup, segmented PSRAM expansion, explicit backlight | A rev 1.3 P4/16 MB target has been reported to reach a visible touch dashboard. Reconfirm actual panel revision and current image. |
| Hosted radio | C6 power cycle, SDIO, modern controller RPC plus compatibility HCI path, readiness gating | Real device has reported hosted transport and working BLE input/output with local plus either remote host. Installed C6 image and sustained four-link radio capacity remain unknown. |
| HID decoding and routing | Portable core, independent host channels, neutral transitions, bounded reports and queues | Host tests passed; latency, queue saturation, simultaneous routes, held states and disconnects require target tests. |
| Enrollment and reconnect | Saved peers, encryption and subscription checks, explicit enrollment, backoff, pause/refresh | Test input identities, both host OS versions, re-pairing, warm boot and reconnect. |
| SD/NVS | Versioned preferences, shared mount serialization, explicit clear, bond store | FAT SD save/recovery, corruption, removal and resets require physical verification. |
| Battery/charger | Shared board CHG_EN, INA226 signed current/voltage, estimate and history | Readback and calculation are implemented. Validate real current direction, battery range, charger behavior, accuracy and persistence. |
| Replaceable presentation | Source-level service interfaces and reference dashboard | Custom UI/headless integration is documented; not a separately compiled stable ABI or a runtime UI toggle. |
| General knowledge | 2,143 indexed records across 14 catalogs | Atomic reference coverage is available; broad catalog entries are not automatically enriched or hardware-validated. |

No claim is made that this is a production-qualified OS, that every hardware subsystem is implemented, or that all compatible devices support all modes. A next integration step should identify exact hardware and chosen modules, establish applicable physical tests, then extend a single coherent capability.

The pre-boot choices already support SD-backed preferences, an entry window and a confirmed clearing workflow. An independently configurable startup-prompt preference and an expanded reset of power-history persistence are candidate enhancements; build and test them together before adopting.

The [Tab5 touchpad and attached keyboard specification](docs/TAB5_TOUCHPAD_KEYBOARD.md) is a completed design plan for a future source-level extension. It explicitly reuses manual pause/resume and existing enrollment, retains bonds, and gates attached keyboard support on verified hardware and safe recovery from event loss. No implementation, target build or physical qualification of that proposal has been performed.
