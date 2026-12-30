# Build, package and deliver

The shipped firmware targets ESP32-P4 using ESP-IDF 5.5.7, ESP-Hosted 2.12.12, esp_wifi_remote 1.6.4, M5Stack Tab5 BSP 1.3.4 and LVGL 9.2.2. The actual resolved components and hashes are in [dependencies.lock](../firmware/ble-switch/dependencies.lock). They are part of the build contract. Review upstream license and compatibility requirements before distributing derivatives.

## Build on your own host

Use an Ubuntu or suitable ESP-IDF development machine, Git, host C compiler, Python, CMake and Ninja. The optional [setup script](../tools/setup-esp-idf-ubuntu.sh) installs the exact SDK for P4 on Ubuntu; run only after reviewing it. It assumes a normal user with sudo. An existing matching installation can be activated instead.

```sh
source /path/to/esp-idf/export.sh
bash tools/build.sh
```

The build script checks IDF version, runs the portable core suite, applies an isolated SDK config generated from committed defaults, validates selected settings, builds and checks artifact layout. If the resolved lock changes, inspect the dependency change before publishing. Use a clean tree and a fresh build directory after a config or SDK change; never delete untracked user work. The script writes generated results under firmware/ble-switch/build and performs no device operation or Git push.

Portable tests alone:
```sh
bash firmware/ble-switch/tests/run.sh
```

The P4 build is independent of a connected device or any particular cloud provider. An optional off-device build agent can invoke the same script from an authenticated, clean checkout with locking, a fast-forward-only update and explicit commit. Capture its actual build output and return code; keep service credentials and machine-specific paths outside the repository.

## Artifacts and provenance

The compiled application, generated bootloader and partition table are selected using ESP-IDF's flash manifest. The verifier checks expected offsets, headers, complete partition/app payload placement, prefix padding and merged length. Keep one published firmware set for one source/lock; a merged image and application-only image are two representations of that set. Record code and dependency identity, source revision or source-file digests, exact toolchain, generated flash arguments, tests, image sizes and SHA-256 in the release manifest. Only replace the current release after the target build and integrity checks pass; record the separate hardware validation status. Do not treat build metadata as proof a device booted.

## Flashing and recovery

The supplied [release](../firmware/ble-switch/releases/README.md) is P4-only. Generated flash args specify **DIO, 40 MHz, 16 MB flash** with bootloader at 0x2000, partition table at 0x8000, app at 0x10000. The generated arguments take precedence over defaults (which request QIO/80 MHz). The custom layout contains NVS at 0x9000 (0x6000), PHY init at 0xF000 (0x1000), factory app at 0x10000 (4 MiB). There are no OTA slots in this layout.

Before an authorized flash establish the precise chip, silicon revision, capacity, partition state, C6 compatibility, current data and recovery method. For a first/full compatible P4 install use the merged file at 0x0; it overwrites NVS and bonds. For an already matching valid layout, app-only at 0x10000 can preserve NVS, bootloader and partition table; it is not a recovery for a bad bootloader or a different layout. Do not use full chip erase or send the P4 image to the C6. Verify downloaded SHA-256 and exact selected image/address, and capture boot logs afterward. Keep a known recoverable original or stock image and backups appropriate to the target.

Example using activated ESP-IDF esptool and an explicitly identified serial port (replace PORT; choose only one relevant image):
```sh
python -m esptool --chip esp32p4 -p PORT flash_id
# Inspect existing layout and save a recovery backup before a write.
python -m esptool --chip esp32p4 -p PORT read_flash 0 0x1000000 tab5-backup.bin
# Initial layout only, after compatibility verification:
python -m esptool --chip esp32p4 -p PORT write_flash 0x0 firmware/ble-switch/releases/control-flash-0x0.bin
# App update only, for a confirmed matching layout:
python -m esptool --chip esp32p4 -p PORT write_flash 0x10000 firmware/ble-switch/releases/control-app-0x10000.bin
```

The application file and merged file are verified mutually corresponding. The firmware image does not replace the C6 controller. See [startup recovery](STARTUP.md) if boot or radio fails.
