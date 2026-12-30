# Tab5 manufacturer specification profile

This is the family-level hardware reference for Control. It records the user-supplied official specification snapshot (received 2026-12-30; source edition/date not supplied) and reconciles differences with the [live M5Stack Tab5 product documentation](https://docs.m5stack.com/en/core/Tab5) consulted 2026-12-30. Neither source identifies the exact unit in hand. For installed hardware, selected build configuration and evidence, see [hardware and provider boundaries](HARDWARE.md), [status](../STATUS.md) and [validation](VALIDATION.md).

## Supplied official specification snapshot

All supplied values are retained below, including those that differ from the subsequently consulted page. These are product specifications, not live telemetry, configured operating limits or acceptance-test results.

| Area | Supplied specification |
| --- | --- |
| Application SoC | ESP32-P4NRW32; 32-bit RISC-V, two high-performance cores at 400 MHz and one low-power core at 40 MHz |
| Wireless module | ESP32-C6-MINI-1U |
| Flash | 16 MB |
| PSRAM | 32 MB |
| Wireless protocols | 2.4 GHz Wi-Fi 6, Thread, Zigbee |
| Antennas | Integrated 3D antenna; two external MMCX antenna ports |
| Display and touch | 5-inch IPS TFT, 1280 × 720 (720p); integrated display/touch IC ST7123 or ST7121 |
| Camera | SC2356, 2 MP (1600 × 1200), MIPI-CSI |
| Audio | ES8388 codec; ES7210 AEC front end |
| Microphones | Dual microphone system with acoustic echo cancellation (AEC) |
| Speaker | 1 W, 8 Ω; NS4150B amplifier |
| Headphone jack | 3.5 mm |
| USB | Type-A host; Type-C USB 2.0 OTG (role wording in supplied snapshot; see reconciliation) |
| RS485 | SIT3088 transceiver; switchable 120 Ω termination |
| External supply | 6–24 V; listed with RS485 in the supplied specification; verify the designated power input and wiring, never apply this range to USB or GPIO |
| Expansion | One HY2.0-4P, one M5-Bus, GPIO_EXT expansion bus |
| Removable storage | microSD slot |
| Stamp expansion | Pads for optional modules such as Cat.M, NB-IoT and LoRaWAN |
| Motion sensing | BMI270, six axes (accelerometer and gyroscope), interrupt wake capability |
| Real-time clock | RX8130CE, timed interrupt wake capability; backup supercapacitor 70,000 μF / 3.3 V, diameter 4.8 × 1.4 mm |
| Reset/boot control | One power button for on/off and download-mode entry |
| Charge management | IP2326 |
| Power measurement | INA226, bus voltage/current monitoring |
| Battery | Removable NP-F550 lithium pack, 7.4 V nominal, 2000 mAh, 14.8 Wh |
| Battery endurance | Approximately 6 h in manufacturer's standard-use scenario: 50% display brightness, Wi-Fi continuously on, background tasks running, 8.23 V full to 6.0 V shutdown threshold |
| Operating temperature | 0–40 °C (supplied product range) |

| Physical specification | Tab5 | Tab5 Kit | Battery |
| --- | --- | --- | --- |
| Product dimensions (mm) | 128.0 × 80.0 × 12.0 | 128.0 × 80.0 × 26.7 | — |
| Net weight (g) | 118.4 | 217.3 | 98.9 |
| Package dimensions (mm) | 148.0 × 103.0 × 21.0 | 191.0 × 103.0 × 25.0 | — |
| Gross/package weight (g) | 161.5 | 280.5 | — |

The standard Tab5 (C145) is sold without the battery; the K145 kit includes the removable pack. Battery presence must be established, not inferred from the product family.

## Reconciliation with the live manufacturer page

The current product table agrees with the supplied part identities and most capacities, including the battery test conditions, and further identifies the PSRAM as octal. The following differences are retained explicitly rather than silently replacing either snapshot. The reason for the differences (documentation revision, assembly change, measurement or correction) is not established.

| Topic | Supplied snapshot | M5Stack page consulted 2026-12-30 | Control interpretation |
| --- | --- | --- | --- |
| P4 high-performance clock | 400 MHz | 360 MHz | Do not set CPU frequency or assume actual core speed from either value. Check silicon, SDK support, generated config and runtime clocks. LP core remains 40 MHz in both descriptions. |
| USB-C | USB 2.0 OTG | USB 2.0 device and charging input | Use the board-specific USB path, not SoC OTG capability alone. No USB host/device service is shipped by Control; verify routing before role tests. |
| Expansion listing | HY2.0-4P, M5-Bus, GPIO_EXT | HY2.0-4P, M5-Bus, Ext.Port (2.54-10P), RS485 (HC1.25-6P), internal USB (MX1.25-4P) | Preserve the supplied nomenclature; identify connectors, pinout, power, muxing and actual attachments before use. |
| Product net weights | Tab5 118.4 g; Kit 217.3 g; battery 98.9 g | Tab5 120.9 g; Kit 217.6 g; battery 96.7 g | Treat as source-specific mechanical data, not tolerances or measured weights. |
| Kit package height | 25.0 mm | 27.7 mm | The other listed package dimensions agree. |
| Gross weights | Tab5 161.5 g; Kit 280.5 g | Tab5 162.8 g; Kit 273.1 g | Keep both source values until the intended SKU/package is verified. |
| Operating temperature | 0–40 °C | Not stated in the consulted specification table | Preserve supplied range as such; confirm exact assembly operating limits before qualifying a thermal application. |

The current page's pin map also lists earlier ILI9881C + GT911 alongside ST7123/ST7121. The shared ST712x touch address alone cannot identify which is fitted. Its charging notes state that charging requires a powered-on, initialized device and that charging is unavailable with the device off; do not infer charging behavior from software enable or a pack voltage. Verify the exact assembly and follow the manufacturer's charging and shutdown guidance. Source: [M5Stack product page and schematic routes](https://docs.m5stack.com/en/core/Tab5); the source edition reported here is an access-date snapshot, not an archived BOM or hardware certification.

## Relationship to Control's current native firmware

Control is an ESP-IDF/FreeRTOS native application on P4, with reusable C modules rather than an isolated process kernel. The P4 runs the application and NimBLE host; the C6 supplies the Bluetooth controller via ESP-Hosted SDIO. BSP ownership, configured features, optional accessories and board capabilities remain distinct. The table maps the hardware profile to existing knowledge and source-level support without inventing a new driver or declaring a feature physically verified.

| Hardware group | Control baseline and next evidence | Existing catalog pointers |
| --- | --- | --- |
| P4, flash, PSRAM | P4 target, 16 MB configured flash, PSRAM enabled; use generated SDK configuration and runtime memory/clock metadata. One factory app slot, not an OTA or multi-app OS layout. Retain the segmented LVGL and hosted transport memory safeguards. | HW-001–HW-008; PAR-001–PAR-032 |
| Display and touch | Tab5 BSP 1.3.4 and LVGL 9.2.2 own display/touch; reference UI uses portrait logical 720 × 1280. Verify panel driver, visible output, touch coordinates and actual supported contact count before a new UI. | HW-015–HW-029; VAR-02 |
| C6 and RF | BLE HID routing uses one hosted radio owner; four configured host connections do not establish controller capacity. Wi-Fi, Thread and Zigbee are silicon/module capabilities, not separate shipped Control services. Verify C6 image, enabled stacks, RF ports and coexistence before extension. | HW-085, HW-090–HW-106; VAR-05, VAR-06; SW-010 |
| Camera and audio | No general-purpose Control camera, recording, playback or AEC service. Add bounded, explicitly activated providers only after verifying actual sensor, codec routing, formats, shared buses, buffers and privacy. | HW-030–HW-054; VAR-03; API-07, API-08 |
| IMU and RTC | Motion/timed wake are hardware capabilities, not implemented Control wake policy. Existing power history uses uptime and boot count, not RX8130CE wall time. Verify wake circuit, backup supply and sleep/recovery paths separately. | HW-055–HW-068; API-09, API-10 |
| Battery and power | Existing shared BSP/expander charge enable, INA226 voltage/current samples and bounded NVS history; percentage is a voltage-based estimate, not a fuel gauge. Use the manufacturer endurance scenario only as a comparison baseline, not a claimed Control runtime. | HW-069–HW-089; VAR-04; HQ-12; API-12 |
| microSD and flash | Serialized FAT microSD mount/access for settings and diagnostic export; internal NVS handles Control state and bonds. Optional card is distinct from flash and PSRAM. Confirm card, mount, recovery and persistence. | HW-107–HW-114; VAR-07; API-11 |
| USB, RS485 and expanders | USB and wired expansion are available hardware paths, not general Control services. Verify connector roles, termination, logic/power domains, shared I2C ownership and exact schematic before use. | HW-115–HW-141; SIG-001–SIG-052; VAR-08; API-14, API-15 |
| Optional modules and mechanics | Stamp module, keyboard, battery, card, USB peripherals, headphones and external antennas must be identified if attached; no assumed accessory or new provider. Mechanical dimensions are design inputs, not acceptance data. | HW-142–HW-155; VAR-01, VAR-09, VAR-10; [keyboard/touchpad proposal](TAB5_TOUCHPAD_KEYBOARD.md) |

For any future diagnostic, distinguish static manufacturer specification, runtime configuration, measured value, invalid/unavailable state and physical test result. Use the existing [component catalog](../inventory/HARDWARE_COMPONENTS.md), [parameter candidates](../inventory/HARDWARE_PARAMETERS.md), [interface research](../inventory/HARDWARE_INTERFACES.md) and [identification checklist](../inventory/HARDWARE_VALIDATION.md) as navigation; no new atomic records are allocated. The original inventory IDs and TSV remain unchanged.

## Engineering acceptance boundaries

- Record actual SKU, board/silicon/panel/pack revisions, current P4 image and C6 firmware; confirm connector and module identity against the matching schematic. Do not drive raw pins or reset/power-cycle a shared device based on this profile.
- Keep the BSP the single shared board-resource owner. Compose only the required providers behind explicit contracts; preserve boot/recovery, memory bounds, radio readiness and data/privacy boundaries.
- Benchmark Control endurance only under recorded conditions: compatible battery, display brightness, actual active radio modes, workload, start/end voltage and measurement method. The vendor scenario is not the default Control configuration (brightness defaults to 100% and no separate Wi-Fi service is shipped). Do not force discharge to a cutoff merely to prove the quoted figure.
- Treat documentation incorporation as knowledge maintenance; this does not alter source configuration, release artifacts, actual hardware support, or any acceptance status.
