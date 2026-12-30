# Hardware identification and provider questions

Open checks and candidate provider operations for hardware exploration. They do not imply that a provider, diagnostic, or API already exists. Perform observation before effects, reserve shared hardware, apply bounded tests and restore state.

## Variant identification

- **VAR-01 — Device model:** Alternatives: C145 standard / K145 kit. K145 includes NP-F550; C145 does not. Identify: Record SKU and inspect installed pack.
- **VAR-02 — Display and touch:** Alternatives: ST7121 / ST7123 / older ILI9881C + GT911. 0x55 alone does not distinguish ST7121 and ST7123. Identify: Record known board revision and driver ID; validate detection.
- **VAR-03 — Camera:** Alternatives: SC2356 name; SC202CS compatible driver. Espressif issue reports compatible driver; part identity remains unverified. Identify: Read sensor ID and inspect part records; do not assume different physical variants.
- **VAR-04 — Battery:** Alternatives: Included, separately fitted, or absent. Presence and electrical readings must be distinguished. Identify: Inspect and record actual pack.
- **VAR-05 — Radio software:** Alternatives: Wi-Fi, Bluetooth, Thread and Zigbee support varies. C6 silicon capability is not proof hosted stack exposes each role. Identify: Record C6 firmware, transport, enabled protocols and versions.
- **VAR-06 — Antenna:** Alternatives: Internal versus external; two external connectors listed. Documentation includes MMCX and SMA wording. Identify: Inspect connectors, routing and fitted antenna.
- **VAR-07 — SD interface:** Alternatives: SPI, 1-bit or 4-bit operation. Physical pins and active mode differ. Identify: Report negotiated mode and clock.
- **VAR-08 — USB paths:** Alternatives: USB-C, USB-A, internal USB connector. Role and data path differ; board docs use different OTG wording. Identify: Trace exact board and controller before implementing role tests.
- **VAR-09 — Accessories:** Alternatives: Keyboard, card, headphones, external modules and fixtures. None may be assumed present. Identify: Discover supported devices and permit not-present status.
- **VAR-10 — Board schematic revisions:** Alternatives: Published schematic is a reference snapshot. Not all manufacturing revisions or substitutions are covered. Identify: Obtain exact schematic revision and BOM for the actual board.

## Open hardware questions

- **HQ-01 — Exact board SKU and production revision:** Record casing/PCB identifiers and obtain matching schematic and BOM
- **HQ-02 — Display controller and touch variant:** Capture driver configuration and reliable device ID
- **HQ-03 — Camera physical part and actual sensor ID:** Inspect device records and verify identity without equating compatible driver and part
- **HQ-04 — Full reference-design BOM and population variants:** Request revision-controlled BOM and population notes; reconcile every reference designator
- **HQ-05 — Passive and protection parts:** Perform annotated schematic-to-BOM reconciliation for each PCB revision
- **HQ-06 — Current drivers and accessible APIs:** Audit exact repository source and build, then map every inventory entry to implementation
- **HQ-07 — Device testing:** Record observed test evidence and exact firmware hash
- **HQ-08 — USB-C data routing and roles:** Trace actual board and enumerate with host computer
- **HQ-09 — Second antenna connector and RF routing:** Trace both RF ports and switch on matching schematic
- **HQ-10 — Headset microphone and channel mapping:** Trace matching circuit and driver; verify plug wiring and input
- **HQ-11 — Electrical limits and calibration:** Validate against exact board schematic and component datasheets
- **HQ-12 — Power and charging state signals:** Verify polarity, shunt, charging state and battery estimation against measurements
- **HQ-13 — Expansion and optional modules:** Inventory specific modules as separate plugin profiles when attached
- **HQ-14 — Security and isolation:** Review firmware and actual enforcement before exposing developer or production APIs

## Candidate capability interfaces

- **API-01 — Discovery:** List components, instance IDs, variant, capabilities, availability and provenance. Boundary: Read only; permissions and compatible version; No inventory entry implies runtime support.
- **API-02 — Status and telemetry:** Read bounded typed values with units, timestamp and freshness. Boundary: Read grant; no secrets in logs; Distinguish unavailable, stale, busy and error.
- **API-03 — Resource lease:** Acquire, release and cancel access to display, camera, audio, SD, buses and radio. Boundary: Exclusive/shared semantics, timeout and cleanup; Owner arbitrates conflicting clients.
- **API-04 — Test execution:** Start bounded test, progress, cancel and retrieve structured result. Boundary: Declared prerequisites, effects and authorization; Report partial and unknown outcomes.
- **API-05 — Display:** Safe pattern rendering, brightness, rotation and restore. Boundary: Visible timeout and restore previous state; Never reset display through raw GPIO.
- **API-06 — Input:** Subscribe to touch and keyboard events with coordinates and timestamps. Boundary: Focus and input routing rules; Preserve escape and recovery access.
- **API-07 — Camera:** Enumerate formats; preview; capture temporary image; stop. Boundary: Explicit consent and recording indicator; Bound frames, memory, duration and retention.
- **API-08 — Audio:** Enumerate routes; bounded playback and capture; select supported volume. Boundary: Explicit microphone permission and visible capture; Avoid silent storage and unsafe volume.
- **API-09 — Sensors:** Read axes, units, sampling rate, freshness and supported ranges. Boundary: Bound rate, power and lease; Separate sensor result from derived orientation.
- **API-10 — Time:** Read RTC and monotonic time; validate time; schedule authorized alarm. Boundary: Clock-setting and wake are protected effects; Time quality and source must be visible.
- **API-11 — Storage:** Select media, inspect, read and authorized test-file lifecycle. Boundary: Use selected-card provider and scoped permission; No formatting, overwrite or independent mount.
- **API-12 — Power:** Read supported measurements, sources, charge state and sample quality. Boundary: Power and charging control privileged; Do not infer battery percentage from raw voltage.
- **API-13 — Connectivity:** Scan, connect, disconnect and report supported radio and network state. Boundary: Explicit network and pairing permissions; C6 firmware determines available protocols.
- **API-14 — USB and serial:** Enumerate supported devices, subscribe to input, exchange scoped frames. Boundary: Declared role, fixture and bus ownership; No raw live-bus writes without explicit authorization.
- **API-15 — Expansion:** Enumerate known connected modules and supported operations. Boundary: Pin capabilities, electrical bounds and owner; No generic power-pin or reset toggles.
- **API-16 — Evidence:** Record test ID, version, conditions, result, errors and user observation. Boundary: User-selected retention and redaction; Do not log recordings, credentials or private content by default.
- **API-17 — Developer API:** Versioned typed commands, capabilities, schemas, subscriptions and cancellation. Boundary: Stable ownership, compatibility and permission policy; An experimental API is not automatically a production guarantee.
- **API-18 — Recovery:** Independent recovery entry and safe restoration of altered settings. Boundary: Separate from test runner and optional media; Verify on real device before claiming recovery.

