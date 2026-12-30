# BLE input switching reference

The platform supports enrolling a BLE keyboard and mouse and selecting local Tab5 and up to two authorized remote hosts. The following investigation records are reusable acceptance topics; see [input service](INPUT.md) for the shipped implementation, limits and integration.

## Input switching investigations

- **SW-001 — Input pairing:** Authorize each BLE keyboard or mouse separately; observe its actual report map, notifications and security state.
- **SW-002 — Destination enrollment:** Pair the Tab5 composite HID identity with Windows and Android in an explicit pairing mode.
- **SW-003 — Destination discovery:** Display saved destinations plus confirmed live state; distinguish an available advertisement from an authorized host; do not claim all remote devices are discoverable.
- **SW-004 — Selected route:** The local Tab5 is always a selectable logical destination; remote routes require an eligible verified connection.
- **SW-005 — Link readiness:** Separate paired, connecting, connected, secured, report-ready, disconnected and unknown; never route to an unready peer.
- **SW-006 — Neutral transition:** Send release/neutral reports before leaving an old host if possible; reset the logical state on the selected new host and prevent stuck input on failure.
- **SW-007 — Persisted trust:** Preserve authorized bonds across normal restart where supported; design explicit forgetting, re-pairing and recovery. Never auto-authorize unknown identities.
- **SW-008 — Input timing:** Bounded queue, separate movement from edges, stale report rejection, retry/backoff and local touch responsiveness.
- **SW-009 — Compatibility:** Test keyboard layout, modifiers, rollover, pointer buttons and wheels, sleep/wake, idle state and OS input recognition.
- **SW-010 — Concurrent links:** Test four simultaneous links (keyboard, mouse and two destination hosts); if the installed controller cannot sustain them, select a deliberate lower-link policy without silently losing input.
- **SW-011 — Privacy:** Keep all input local to the selected path; no capture of typed content, recording, network forwarding or server dependence by default.
- **SW-012 — Physical acceptance:** Document exact versions, measured switching delay, link/retry counters and repeated successful switching, including error paths.
