# Tab5 hardware and provider boundaries

The standard Tab5 is a resource-constrained embedded platform with a main ESP32-P4 and an ESP32-C6 companion. Family capabilities are starting points. Check the actual model, assembly, silicon revision, panel, power and schematic before applying electrical or firmware details.

The [manufacturer specification profile](TAB5_SPECIFICATIONS.md) preserves the owner's complete supplied Tab5 specification, reconciles differences with the current M5Stack product page, and maps hardware capabilities to existing Control modules and catalog IDs. It is family-level reference evidence, not runtime configuration or physical acceptance.

| Subsystem | Family capability / selected platform |
| --- | --- |
| Main SoC | ESP32-P4, application and host stack; tested target reported rev v1.3, 16 MB flash, 32 MB PSRAM |
| Display/touch | 5-inch 1280×720 family, portrait logical 720×1280; ST7121/ST7123 and other variants require their correct BSP driver; serial observations identified board version 3 and ST712x touch |
| Radio | Separate ESP32-C6 controller, SDIO hosted transport, BLE and Wi-Fi share resources; exact C6 image must be established |
| Shared I2C | GPIO31 SDA and GPIO32 SCL in board reference; PI4IOE expanders at 0x43/0x44; actual bus response is not proof of component function |
| Power | 2S battery kit, INA226 monitor, IP2326 charger; verify battery presence, revision and compatible pack |
| Storage | Internal flash/NVS versus PSRAM versus FAT microSD are different resources; mount, capacity, removal, durability and ownership require checks |
| Camera/audio/motion/time | Family lists SC2356 CSI camera, ES8388/ES7210 audio, BMI270 IMU, RX8130CE RTC; these have no general implemented provider in this application |
| Expansion | USB, RS485, external ports, M5-Bus; verify role, routing, voltage and accessories before use |

The installed radio's controller is distinct from the P4 host. Host connection limits do not configure controller connection pools. The pinned configuration uses P4 SDIO slot 1 CMD13 CLK12 D0–D3 11/10/9/8, reset GPIO15 active-high release, and hosted transport memory in PSRAM. These are selected build choices scoped to the Tab5 target, not a universal pinout.

The shared BSP owns display initialization, the internal I2C bus and expanders. The battery and charger code accesses the board through that provider. Do not create a second bus owner or blindly reset nearby outputs. A bounded diagnostic may read chip/flash/partition metadata, check allocator integrity or safely probe applicable addresses; ACK is evidence of address response only. Run independently selected component functional tests with exact scope, effects, timeout, evidence and cleanup. A diagnostic app cannot recover the exact firmware it overwrote by inspecting itself.

Use [component catalog](../inventory/HARDWARE_COMPONENTS.md), [interfaces](../inventory/HARDWARE_INTERFACES.md), [parameters](../inventory/HARDWARE_PARAMETERS.md), [validation candidates](../inventory/HARDWARE_VALIDATION.md), and [upstream references](REFERENCES.md). Relevant IDs include HW-075, HW-085, HW-097, HW-136–HW-140 and SW-010.
