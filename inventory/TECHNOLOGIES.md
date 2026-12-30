# Libraries, tools and platform resources

Technology candidates with their role. This list is not a dependency lock, source import, compatibility claim or recommendation to install every library. Check upstream documentation, licenses, versions and actual target support. Presence of a host utility does not imply target availability.

## Named software resources

- **TECH-001 — Arduino core:** Target application framework and sketch API; distinct from board-specific runtime.
- **TECH-002 — M5Unified:** Board abstraction for display, touch, power and input; provider boundary, not universal device support.
- **TECH-003 — FreeRTOS:** Task scheduling and synchronization substrate; operation semantics remain above it.
- **TECH-004 — LittleFS:** Embedded file-system resource for bounded local persistence.
- **TECH-005 — SD / SD_MMC:** SD card transport and filesystem facade; separate from ownership and custody.
- **TECH-006 — SdFat:** FAT/exFAT-related storage adapter candidate; license and target compatibility need review.
- **TECH-007 — FatFs:** Filesystem library interface, independent of mount, allocation and permissions.
- **TECH-008 — NVS:** Key-value persistence interface; classification and flash lifecycle remain separate.
- **TECH-009 — Arduino Preferences:** Higher-level preference/persistence wrapper; not a general object store.
- **TECH-010 — lwIP:** Socket networking interface; distinguish reachability, identity, and application transport.
- **TECH-011 — Wi-Fi API:** Radio network control API; does not promise link or service availability.
- **TECH-012 — BLE API:** BLE discovery and connection interface; paired identity and input grants are separate.
- **TECH-013 — USB host API:** USB host lifecycle and transport interface; separate mount and transfer policy.
- **TECH-014 — USB serial / JTAG:** Board-dependent developer and serial communications interface.
- **TECH-015 — HTTP client:** Request/response implementation surface; separate authentication and message contract.
- **TECH-016 — Mbed TLS:** Cryptographic primitive library candidate; algorithm choice, trust, key custody and protocols remain separate.
- **TECH-017 — OpenSSL host stubs:** Host-side test substitution; not evidence of target cryptography.
- **TECH-018 — Certificate bundle API:** Trust-anchor loading interface; freshness and verification policy require explicit decisions.
- **TECH-019 — ESP OTA API:** Update/partition operation API; recovery, signature policy and safe activation remain independent.
- **TECH-020 — LVGL port:** Native display/UI integration layer; not the interaction semantic model.
- **TECH-021 — minimp3:** MP3 decoding library; separation from media lifecycle, playback provider and license review.
- **TECH-022 — JPEG encoding driver:** Image encoding interface; separate from capture permission and storage.
- **TECH-023 — pyserial:** Host-side serial transport dependency for utilities; distinct from device endpoint.
- **TECH-024 — jsonschema:** Validate JSON structures on a host; schema conformance does not prove runtime behavior.
- **TECH-025 — SQLite:** Host database engine reference in data tooling; not an adopted target database.
- **TECH-026 — Python requests:** Host HTTP client library; transport availability and authorization separate.
- **TECH-027 — zlib:** Compression and decompression on supported targets; bound output and verify integrity.

