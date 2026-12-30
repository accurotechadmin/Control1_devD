# Settings, storage and diagnostics

## State ownership

| Data | Location and lifetime |
| --- | --- |
| Twelve startup preferences | FAT microSD /set/control.cfg, CONTROL 1 and numeric values, bounded by settings.h/c |
| Saved route selection | SD asynchronously and Control NVS fallback |
| Peer identity and Bluetooth bond data | Internal NVS and NimBLE bond store; no export or repository inclusion |
| Per-peer pause | Session-local; initial input pause follows startup option |
| Power history | Internal NVS powerhist, versioned and image-bound |
| System event log | Bounded volatile PSRAM ring; explicit SD JSON export |

The settings service serializes SD acquisition with a shared mutex. Writes to a temporary file, backup/rename and fallback reading reduce partial-file risk. The writer coalesces route changes; settings and export share mount/unmount access. Validate settings fields, version and ranges at read; defaults work when SD absent. No card format is automatic.

The boot prompt appears for three seconds when a config or backup exists; tap to enter preferences, save before radio startup, or reboot. Without an existing file the code attempts default save. Defaults and supported choices are defined in `settings.c`:

| Option | Default | Range |
| --- | ---: | --- |
| Brightness % | 100 | 20–100 |
| Route mask | 1 | 1–7 |
| Bluetooth enable | 1 | 0–1 |
| Reconnect keyboard and mouse (each) | 1 | 0–1 |
| Start input paused | 0 | 0–1 |
| Scan seconds | 10 | 5–30 |
| Pairing seconds | 90 | 30–120 |
| Retry base seconds | 5 | 3–20 |
| Advertising interval ms | 150 | 100–500 |
| Input connection interval ms | 50 | 30–100 |
| Notification pacing ms | 10 | 10–40 |

Settings/Devices controls separate reset route, clear scan, forget all and reset Control state. Pre-boot clear deletes only /set contents recursively, clears Control NVS and marks a pending NimBLE bond wipe before HCI starts; reboot is required and the operation can fail. Runtime CMD_RESET_ALL clears Control namespace and bonds; it is not an erase of all flash, SD or power history. The power history reset is separate. Reserve /set for Control; never place unrelated data there. Any new shell must explicitly confirm destructive operations and handle partial results. An optional persistent prompt preference or comprehensive reset may be added with clear namespace boundaries and hardware tests.

## Diagnostics and export

The logger retains 192 events with sequence, uptime, level, component and bounded message in PSRAM, independent from console serial. It displays recent events and tracks overwritten count. Export takes a copy, mounts FAT SD, creates a unique control-*.json name, writes temporary data and renames, then unmounts. Long filenames are enabled in generated config. The log is volatile—export before reboot and remove the card only after successful unmount. Use event summaries, return codes, link state and counters, never typed input, captured HID payloads, passkeys, secrets, or unnecessary unique identifiers. No background recording or server dependence.

For health tests prefer existing providers and separate read-only inventory from functional tests. Report pass, fail, unsupported, unavailable, not run and inconclusive distinctly; initialization or an ACK is narrower evidence than full function. Capture image identity and reset reason. A new application can add camera/audio/IMU/storage checks one at a time with explicit effects, timeouts, cleanup and test evidence.
