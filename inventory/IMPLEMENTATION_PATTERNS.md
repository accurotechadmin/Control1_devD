# Implementation building blocks

Practical technical patterns for developers selecting a small app, appliance, modular firmware, or connected ecosystem. All items are design and engineering candidates, not an implemented codebase. Numeric sizes, rates and versions are investigation leads only unless a specific build or hardware profile establishes them.

## Native platform and boot

- **IMP-001 — Target profiles:** Separate board family, assembly revision, silicon, panel/touch pair and companion firmware; choose drivers for verified combinations.
- **IMP-002 — P4 silicon variants:** The selected SDK and board configuration must distinguish pre-v3 and later silicon when relevant.
- **IMP-003 — Native SDK path:** ESP-IDF and C APIs can be used directly; examine BSP, SDKConfig, component versions and hosted transport.
- **IMP-004 — Arduino integration path:** Evaluate Arduino-ESP32 plus M5Unified/M5GFX for rapid firmware development; compatibility with C6, panel and silicon must be tested.
- **IMP-005 — Known-version experiments:** Arduino ESP32 3.3.7 and 3.2.2, M5Unified 0.2.23 and M5GFX 0.3.1 are useful version investigation leads, not a locked compatible combination.
- **IMP-006 — PlatformIO path:** Pin platform package, board, dependencies and partitions; isolate generated images from editable assets.
- **IMP-007 — Protected recovery:** Boot a minimal known-good UI or recovery mode without optional SD cards, radio or valid app settings.
- **IMP-008 — Flash layout:** Choose bootloader, partition table, NVS, app slots, persistent store and capacity deliberately.
- **IMP-009 — Dual app slots:** A/B app and OTA selection is an option; partition changes or merged-image writes can invalidate persistent data.
- **IMP-010 — Update validation:** Verify image target, size, digest, version, storage and power; define confirmation and rollback separately.
- **IMP-011 — Merged images:** Full-image offset and covered ranges depend on build; do not use an app-only offset without the matching partition/bootloader.
- **IMP-012 — Recovery evidence:** Back up and verify actual recoverability before flashing, erase, repartition or companion changes.
- **IMP-013 — Boot health:** Record reset cause, boot milestones, safe-mode entry and crash loops; optional provider failure must be isolated.
- **IMP-014 — Optional application intake:** Detect compatible packages, stage and validate; a discovered package is never implicitly trusted or executed.
- **IMP-015 — Runtime extension choices:** Compare a single-purpose sketch, trusted compiled modules, bounded declarative apps, scripting and process isolation; don't imply native sandboxing.

## Concurrency and shared resources

- **IMP-016 — Cooperative loop:** Small operations and explicit ticks can simplify ownership; long blocking work causes input and sampling delays.
- **IMP-017 — Worker tasks:** Use bounded asynchronous work for discovery, connection, decode or copy; communicate with UI via messages.
- **IMP-018 — ISR discipline:** Interrupt callbacks signal/queue work; avoid blocking, file I/O or rendering in ISR context.
- **IMP-019 — Single provider ownership:** Avoid competing initialization or uncontrolled writes to shared I2C, DSI/CSI, audio, USB, radio and storage.
- **IMP-020 — Lease lifecycle:** Acquire, validate, execute, stop, drain, release and report cleanup; timeout alone does not prove cancellation.
- **IMP-021 — Cancellation and progress:** Define state transitions for unavailable, running, cancelled, partial, failed and unknown.
- **IMP-022 — Memory capabilities:** Distinguish internal RAM, DMA-compatible buffers, PSRAM, stack, heap and flash; allocate for purpose.
- **IMP-023 — Buffer lifetime:** DMA/decoder/audio callbacks may still own buffers after request returns; stop and drain before free.
- **IMP-024 — Backpressure:** Bound queues; distinguish overflow, stale input, dropped packets and real link failure.
- **IMP-025 — Timing budget:** Use monotonic clocks, bounded work and measured latency; do not assume hard real-time scheduling.
- **IMP-026 — Resource contention:** Measure worst-case display redraw, capture, storage, BLE/Wi-Fi, background processing and interaction.
- **IMP-027 — Fault containment:** Safe degraded modes, bounded retry/backoff, resource reset and recovery; never mask a failure as success.

## Input and radio

- **IMP-028 — HID report parser:** Inspect report map, references, usage pages, report IDs, sizes and bounds; boot vs report protocol and bitmap keyboard support differ.
- **IMP-029 — Keyboard state normalization:** Track modifiers, key down/up, repeats, rollover and layout independent of physical transport.
- **IMP-030 — Mouse state normalization:** Track relative X/Y, vertical/horizontal wheel and button transitions; distinguish motion from button edges.
- **IMP-031 — HID link security:** Pairing UI, passkey, encryption, authenticated keyboard pairing, bond retention, peer identity and revocation.
- **IMP-032 — BLE discovery:** Advertising observations have timestamps, address/type, RSSI, optional name and services; not every paired host advertises.
- **IMP-033 — Privacy addresses:** Do not equate mutable randomized addresses and displayed names with durable trusted identity.
- **IMP-034 — Per-role reconnect:** Restore verified bonds for each role independently; re-discover and subscribe; no silent new pairing.
- **IMP-035 — Retry pacing:** Serialize security operations, fair retry and bounded exponential delay; do not stall UI or thrash the radio.
- **IMP-036 — Input queue discipline:** Coalesce movement without losing button edges; suppress delayed keystrokes and repeat after faults.
- **IMP-037 — Idle peripherals:** No reports may be normal; discriminate inactivity, format failure, queue loss and actual disconnection.
- **IMP-038 — Safe routing:** Send neutral state to previous recipient before target change where possible; block held input from crossing unintentionally.
- **IMP-039 — Touch arbitration:** Local touchscreen remains independent of remote input destination; choose focus, pointer and gesture priority.
- **IMP-040 — Radio inspection:** Scope BLE RSSI and selected GATT characteristics with explicit consent, freshness and bounded hex previews.
- **IMP-041 — Advertisement field decoding:** Vendor-specific byte maps need documented format; unknown means unknown, not zero.
- **IMP-042 — Mapped input:** Optional local automation from qualified sensor fields; arm explicitly, hysteresis, debounce and rate-limit edges.
- **IMP-043 — Radio limits:** C6 protocol radio is not raw spectrum analysis, calibrated interference detection, arbitrary proprietary RF or Bluetooth Classic.
- **IMP-044 — Coexistence:** Wi-Fi station/AP and BLE scan, connection and GATT operations contend for shared radio; test simultaneous roles.
- **IMP-045 — USB HID host:** USB-A HID support depends on host stack, enumeration, port power, descriptors and hub compatibility.
- **IMP-046 — Attached keyboard:** Optional Tab5 keyboard via extension interface has its own controller and reports; validate model, bus and key mapping.
- **IMP-047 — Pairing logs:** Record roles, timestamps, state, counters and errors; never typed text, passkeys or bond material.

## Storage and exchange

- **IMP-048 — Internal storage:** Keep firmware, NVS and persistent user storage distinct; capacity depends on partitions.
- **IMP-049 — Card identity:** Bind persistent references to an identified card/volume; revalidate generation after removal/reinsert.
- **IMP-050 — Live drives:** Represent local, SD, USB and remote providers with availability, mount mode and permissions.
- **IMP-051 — Filesystem choices:** Evaluate LittleFS, FAT/FatFs, SD_MMC and exFAT where supported; distinguish import-only from writable.
- **IMP-052 — USB mass storage:** Verify BOT/SCSI support, logical block size, controller role and file format; external SSD power may matter.
- **IMP-053 — File browser:** Bound listings, paginate, search and preview; preserve selection and navigate across supported roots.
- **IMP-054 — Verified copy:** Stage to destination, verify length/hash, publish only on success and resolve name collision explicitly.
- **IMP-055 — Move and delete:** Cross-volume move requires verified copy then removal; use trash where supported; no silent overwrite.
- **IMP-056 — Journaled replacements:** Use prepare/stage/commit/readback/recovery for single-file changes; not a general multi-object transaction guarantee.
- **IMP-057 — Power-loss handling:** Test truncated writes, full storage, invalid metadata, unexpected removal and unknown commit outcome.
- **IMP-058 — Project manifests:** Store membership as references; guard removal and rename when referenced or dependency checks fail.
- **IMP-059 — Immutable attachments:** Hash-addressed media with verified readback and scoped retention; reference checks before cleanup.
- **IMP-060 — Annotations:** Store anchor, target identity/revision, normalized coordinates or text span, parent/context and provenance.
- **IMP-061 — Workspace persistence:** Keep snapshots, settings, drafts and durable user documents distinct.
- **IMP-062 — Backup sets:** Capture selected data and configuration with manifest, encryption option, verification, recovery route and restore check.
- **IMP-063 — Secret exclusions:** Do not export credentials, tokens, secret text, key data or sensitive clipboard content accidentally.
- **IMP-064 — Remote exchange:** Treat phone/browser relay, serial transfer, HTTP import and sync as optional scoped providers; receipt and effect separate.
- **IMP-065 — Clipboard history:** Local text history, pin, search, edit, re-copy, clear, retention and sensitive-field exclusion; optional cross-device exchange.
- **IMP-066 — Conflict handling:** Use identity/revision and explicit keep/merge/replace decisions; do not infer equivalence by filename.
- **IMP-067 — Offline-first operation:** Keep essential functions independent of SD, server or network where appropriate; no silent fallback that loses data.

## Measurement, media and applied apps

- **IMP-068 — Observation model:** Separate sample, source, units, timestamp, validity, calibration and derived interpretation.
- **IMP-069 — Sensor polling:** Define sample frequency, capture duration, buffering, dropped count and timestamps; measured timing is not nominal timing.
- **IMP-070 — Clock quality:** Validate RTC, distinguish monotonic elapsed time from wall time and record time-source changes.
- **IMP-071 — Motion baseline:** Calibrate accelerometer/gyro orientation and baseline; distinguish stationary estimates, vibration and actual confirmed stops.
- **IMP-072 — Feature windows:** Derived short/long windows, weighted features, thresholds, hysteresis, adaptive baselines and uncertainty.
- **IMP-073 — Pattern vocabulary:** Named patterns, stable IDs, confidence and annotations; user-confirmed labels separate from inferred classes.
- **IMP-074 — Activity mode profiles:** Configure delivery, walking, cycling or other context; avoid merging incompatible learning baselines.
- **IMP-075 — Fault and anomaly detection:** Quarantine invalid samples, surface gaps and separate health alerts from conclusions.
- **IMP-076 — Session recorder:** Start/stop, checkpoint, raw sample retention, event marks, summary and export.
- **IMP-077 — Delivery workbench:** Track explicit exit/return stops, interval pace, rolling trend, goal and evidence without claiming GPS or actual speed.
- **IMP-078 — Capture intent:** User-triggered camera/mic capture with visible state, explicit destination, cancellation and verified receipt.
- **IMP-079 — Camera pipeline:** CSI, ISP, JPEG, frame timeout, PSRAM and shared display rail; buffer ownership and cleanup.
- **IMP-080 — Audio capture pipeline:** I2S input, microphone front end, sample rate/channels, bounded duration, level and privacy.
- **IMP-081 — Audio playback pipeline:** Read/stream local WAV or MP3, decode blocks, queue, pause/stop/seek where supported and handle card removal.
- **IMP-082 — Waveform and meter:** Scope PCM peaks, waveform and stereo levels; frequency estimates require actual processing.
- **IMP-083 — Audio sequencing:** Original/user-authorized samples, pad bank, mixer, tempo, pattern, live loop, song arrangement and project references.
- **IMP-084 — Precision media editing:** Range select, zoom, exact time/frame, trim, undo and draft buffers; prevent mutation during playback.
- **IMP-085 — Media previews:** Bound dimensions and byte size, validate headers, lazy decode, cache and use placeholders on corrupt content.
- **IMP-086 — Drawing and image markup:** Normalized regions, overlays, annotations, export and source preservation.
- **IMP-087 — Graphics performance:** Measure partial updates, animation, idle-only redraw, rotation, touch scaling, and memory requirements.
- **IMP-088 — External location and sensors:** GPS, compass, ambient light, environmental sensors or calibrated instruments require verified hardware when unavailable onboard.

## Developer and delivery practice

- **IMP-089 — Reproducible toolchain:** Record compiler, SDK, board package, library versions, SDKConfig, clean/dirty state and build command.
- **IMP-090 — Portable core tests:** Isolate meaning, parsing, state transitions and algorithms from device drivers where useful.
- **IMP-091 — Host fakes:** Simulate storage removal, time, BLE reports and UI inputs; fake pass is not device acceptance.
- **IMP-092 — Target compilation:** Verify correct architecture, profile, dependencies, image size and partition fit.
- **IMP-093 — Binary packaging:** Record app/merged payload, offsets, manifest and SHA-256; verify ZIP integrity and independent readback.
- **IMP-094 — Artifact retention:** Keep known-good images, build reports and recovery assets accessible; build artifacts may expire.
- **IMP-095 — Physical acceptance:** Record board, exact artifact, test conditions, observed result, operator report and limitations.
- **IMP-096 — Diagnostics interface:** Basic and advanced parameter pages, safe patterns, progress/cancel, restore and explicit unsupported results.
- **IMP-097 — Fault injection:** Exercise timeout, allocation failure, queue overflow, parse errors, auth denial, disk full, disconnection and partial effects.
- **IMP-098 — Performance budgets:** Measure RAM, stack, flash, latency, sampling gaps, power and thermal behavior along meaningful workloads.
- **IMP-099 — Developer tools:** Serial terminal, structured redacted logs, API explorer, build manager, test runner and firmware inspector.
- **IMP-100 — Host asset pipeline:** Generate visual assets and test fixtures from editable originals with reproducible scripts; do not commit unnecessary build output.
- **IMP-101 — Deployment boundaries:** Build and publish are distinct from flashing, formatting, server configuration or executing commands.
- **IMP-102 — License review:** Check libraries, datasets, assets and distribution rights before adoption; private research is not publication permission.
- **IMP-103 — Metadata and documentation:** Record decision, alternative, evidence, uncertainty, support status and owner independently.
- **IMP-104 — Review and migration:** Version schemas, settings and packages; provide compatibility, migration, rollback and recovery where necessary.

## Remote and cross-platform systems

- **IMP-105 — Windows native companion:** C/GCC GNU23, Win32 UI, secure credential storage, clipboard APIs and ARM64 or emulation support to investigate.
- **IMP-106 — Android companion option:** Native app integration, supported Bluetooth host behavior, permissions, USB roles and background restrictions.
- **IMP-107 — Browser relay:** Use a separately authorized companion or gateway for browser operations; distinguish reading/extraction from unrestricted remote control.
- **IMP-108 — Responsive web:** Semantic HTML, adaptive layout, keyboard/touch accessibility, focus, reduced motion and progressive enhancement.
- **IMP-109 — Device enrollment:** Durable identity, scoped tokens, approval, revoke, re-enrollment and offline behavior.
- **IMP-110 — Server jobs:** Bounded job queue, idempotency, cancellation, status, result and audit; no general credential-bearing command channel.
- **IMP-111 — Service reachability:** Distinguish Wi-Fi association, IP, DNS, TLS, authentication and app service responsiveness.
- **IMP-112 — Session renewal:** Use supported refresh/reauthorization, expiring tokens and safe retries; avoid repeated plaintext credentials.
- **IMP-113 — Shared hosting:** PHP/database/static resources where supported; account limitations, SSL and separation of secrets from web root.
- **IMP-114 — Linux build and service host:** Provision users, packages, storage, domain routing, TLS, access controls, backups and monitoring deliberately.
- **IMP-115 — Data synchronization:** Choose local/remote custody, encryption, conflict handling and user-controlled sync; minimize data movement.
- **IMP-116 — Device management UI:** Inventory owned devices, status, authorized operations and version/support boundaries.
- **IMP-117 — Public package catalog:** Separate private source, staged publication, compatibility and signed/verified release records.
- **IMP-118 — Remote rendering:** Delegate only scoped work to a remote renderer, with explicit input, output, timing, policy and fallback.
- **IMP-119 — Platform support matrix:** Record device/OS/browser/version, input/assistive support, conditions, critical journeys and tested outcomes.

