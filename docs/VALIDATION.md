# Verification and acceptance matrix

Record what was tested, source/image identity, tool versions, actual board/panel/C6 image and power/accessory conditions, expected behavior, result and failure evidence. Use tests proportional to the capability; each level establishes a specific fact.

| Gate | Success criteria |
| --- | --- |
| Portable C logic | Descriptor bounds, malformed/short input, rollover, relative mouse, multi-selection, held-key/button neutral transitions, independent channels; existing suite runs with warnings-as-errors and UBSan. |
| Target compilation | P4 target, pinned SDK/lock, generated config including hosted PSRAM and 64B cache, correct partition; no source or dependency mismatch. |
| Artifact integrity | Hash each exact binary, verified image magic and offsets, app matches its slice in merged image, size fits partition, recovery guidance. |
| Boot/display | Cold and warm boots reach app_main, visible backlight, touch, valid UI memory, no restart loop, status remains usable when radio fails. |
| Radio | SDIO ready, controller/compatibility path, actual HCI sync, bounded discovery; no automatic authorization. |
| HID input | Pair intended keyboard/mouse, validate report type and encryption, confirm actual modifiers, button, motion and wheel, reject incompatible reports. |
| Remote output | Each host separately, encrypted/bonded identity, correct CCC readiness, benign text field and motion; disconnect/reconnect and OS lock/sleep. |
| Concurrent links | Both outputs with keyboard, then mouse; record capacity and actual link status, per-kind notification/errors and physical delivery. |
| Routing safety | Select multiple, switch held input, pause/refresh/forget, queue overflow and disconnect; no stale playback or stuck states; confirm neutral recovery. |
| Power | Valid/unknown/range flags, signed current with actual charge/discharge, compatible pack, charge-enable readback, estimate boundaries, history across reboot/reset. |
| SD and NVS | FAT mount/save, absent card, invalid config/backup, clear confirmation, unmount, JSON export; verify appropriate persistence and no unrelated data loss. |
| Custom integration | Single provider initialization, no blocked UI during I/O, sufficient memory, local report ownership, pairing prompts/authority and recovery. |

Physical testing should use harmless inputs and preserve a recovery path. Add one device or capability at a time; export event traces before reboot. Report observed or reported physical results with image and hardware scope; don't conflate an advertised capability, compiled code, ACK, successful notification submission or user report with a full acceptance suite.

## Diagnostic isolation

ROM invalid header → verify offset/bytes. Before app_main → capture panic/reset and configuration. Display without dashboard → inspect backlight and LVGL pools. SDIO failure → C6 power/reset/transport. RPC failure → inspect actual HCI sync. Discovery failure → scan state and counts. Link/delivery failure → saved identity, encryption, subscriptions, active/rejected link count, HCI code, per-kind queues. Power observation → physical pack, raw INA226, charge enable direction/output/high-Z, current calibration. SD errors → mount, format, permission/free space, write/rename and unmount.

For new hardware providers, separate identity, read-only inventory and independently invoked functional checks. Use bounded timeouts, restore shared resources, test applicable variant and reject unsupported operations. A bus ACK isn't a health test; unknown remains unknown.
