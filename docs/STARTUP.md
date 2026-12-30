# Startup, memory and recovery

Startup stability is a platform capability. Verify each stage separately: ROM/bootloader, partition/app load, scheduler and application entry, display/touch, UI memory, hosted SDIO, controller initialization, NimBLE synchronization, then GATT operations.

| Observed symptom | Investigate |
| --- | --- |
| Repeated ROM invalid header | Verify actual downloaded bytes, selected file and write offset; check P4 bootloader magic at 0x2000 and partition/app placement. A valid repository binary does not establish transmitted bytes. |
| Restart before app_main | Inspect reset reason/panic, internal heap and scheduler allocations, hosted memory pool config; capture serial output and isolate additions. |
| LCD initializes but black screen | Explicit backlight, brightness, correct panel/touch variant and display lock; distinguish initialized driver from visible frame. |
| UI pool unavailable | Inspect LVGL allocator size and actual free/largest PSRAM block; do not assume total PSRAM is one usable chunk. |
| Warm-reset SDIO enumeration timeout | Check C6 power cycle, settle times, reset polarity, pins and transport diagnostics. |
| C6 controller-init RPC rejected | Distinguish hosted transport vs RPC compatibility; attempt HCI only through supported compatibility path; gate readiness on NimBLE sync. |
| HCI sync succeeds but discovery empty | Check scan phase/result, advertisements and HID service candidates before attempting enrollment. |

Selected startup safeguards:
- ESP-Hosted 2.12.12 prefers PSRAM transport pools so internal memory remains for scheduler/early startup. L2 cache line is 64 bytes for alignment compatibility. Verify both in generated sdkconfig, not only defaults.
- LVGL 9.2.2 TLSF has a size-dependent maximum pool block; add up to 192 KiB via individually legal, at most 32 KiB PSRAM chunks with actual allocator checks. Keep the BSP pool and use a visible error if insufficient UI heap; do not start radio after failed dashboard setup.
- Bring up display and backlight before radio; log reset reason, phase checkpoints, internal free and largest block, PSRAM free; allow first frame before optional logger and radio. Logger allocation failure is nonfatal. Panic reboot delay is ten seconds.
- C6 power is cycled through BSP WIFI feature (350 ms off, 500 ms settling). Reset GPIO15 high release is the configured hosted setting. An older installed controller may already be enabled and reject the modern init RPC; actual HCI sync within the bounded window is the readiness gate.
- Keep pairing/route controls dependent on real synchronization. After sync, the source prioritizes advertising; discovery is user-initiated through the Devices UI (including selecting an input slot when no results exist), with bounded scanning and no auto-pairing. Distinguish physical transport, controller RPC, host init, HCI sync, advertisement and HID readiness.

## Flash recovery

The merged P4 image is offset-zero and includes bootloader at 0x2000, partition table at 0x8000, app at 0x10000 and padding over NVS. The app-only file is for a confirmed matching factory partition at 0x10000. Never interchange them or flash to the C6. Verify hash, size and flash layout before and after any authorized write. Use an independently established recovery route and preserve existing flash/settings as needed. See [build](BUILD.md) and [release](../firmware/ble-switch/releases/README.md).

The physical observations supporting the startup approach include P4 execution, PSRAM memory test, visible display/touch, warm-reset SDIO issues and successful display recovery after moving hosted buffers and segmenting the UI pool. They are scoped to tested configurations; a new build or panel can regress them.
