# BLE HID input and routing service

## Behavior and trust

Keyboard and mouse are separate BLE HID peripherals; the P4 NimBLE host uses the C6 controller as central toward inputs and peripheral toward destination hosts. The local Tab5 route needs no radio link. Remote destinations use a composite BLE HID service named Control Tab5. The supplied screen labels remote slots Surface and Phone; they are logical slots for authorized hosts, not architectural dependencies or mandatory OS brands.

Peers have distinct saved, connected, secured, subscribed, ready, paused and reconnecting states. Input enrollment requires an empty slot and compatible discovered report map. Destination enrollment is explicit, one at a time and time-limited. Bonded private-address links remain provisional until encrypted bonded identity matches an authorized peer. Unresolved or unauthorized links are rejected and tracked through termination. Just Works may be encrypted but provides no MITM authentication; support passkey/numeric comparison where negotiated and avoid logging the values.

## Reusable interfaces

| Action | Command and parameters |
| --- | --- |
| Scan/start/stop | CMD_SCAN_START, CMD_SCAN_STOP; read scan IDs from current snapshot |
| Enroll input | CMD_PAIR_INPUT, a=0 keyboard or 1 mouse, b=current scan ID; stale IDs rejected |
| Enroll output | CMD_ENROLL_OUTPUT, a=0 first or 1 second remote slot; initiate pairing on that host during its window |
| Select routes | CMD_SELECT, a=mask (1 local, 2 first remote, 4 second remote); CMD_TOGGLE_ROUTE, a=route index 0–2 |
| Pause or reconnect | CMD_TOGGLE_PEER_PAUSE, CMD_REFRESH_PEER, a=peer index 0–3; group pause commands available |
| User pairing confirmation | CMD_PASSKEY, a=0–999999; CMD_CONFIRM, a=0 decline/1 accept; CMD_CANCEL |
| Forget | CMD_FORGET, a=peer index; CMD_FORGET_ALL and CMD_RESET_ALL require explicit confirmation |

Use `switch_command` to enqueue, `switch_snapshot` to observe status and readiness, `switch_local_input` to consume local reports. The command queue is bounded (16), snapshots are single-slot, local reports queue to 64; check return values and avoid assuming success from enqueue. The input queue is consumed by one owner. The default local UI is best effort.

## HID parsing and output

The input client discovers service 0x1812, report map 0x2A4B, report characteristics 0x2A4D, CCC and report-reference descriptors, validates keyboard/mouse mappings and subscribes to inputs. The portable parser supports bounded keyboard usages/modifiers, relative X/Y, wheel and buttons; it rejects malformed/oversized descriptors, short reports, rollover/error values and unsupported formats. It does not forward arbitrary vendor or consumer controls, absolute pointers, horizontal wheel, full NKRO or arbitrary layouts. Output is an eight-byte keyboard report with up to six key usages and a four-byte three-button relative mouse report. Local adapter has a basic US mapping and LVGL pointer/key behavior.

Route readiness is independent per destination and report kind. Neutral reports are attempted when readiness or selection changes; held keys/buttons are blocked on newly eligible routes until physically released. Input disconnect clears only its own type. Mouse button state persists across wheel-only reports. Separate bounded queues by host/report kind (depth 24) coalesce bounded relative movement with same button state, pace notifications, back off on failures, and on overflow insert neutral plus latest state. Queues are cleared when readiness is revoked; do not interpret accepted notification counters as OS delivery.

## Link capacity and timing

The P4 host allows four connections; the installed C6 controller configuration is distinct. HCI status 0x07 (NimBLE 0x207 / decimal 519) indicates controller memory capacity exceeded. It has been observed while advertising with two tracked links, which does not prove a two-link physical maximum. Provisional/rejected links may still occupy capacity. C6 controller settings such as maximum connections and reserved memory depend on its actual image; upstream defaults are insufficient evidence.

Serialize scan, initiation and enrollment; allow advertising cancellation to settle; defer retries while radio is busy; prioritize manual enrollment/refresh; rotate input retries and back off unstable links. Destination reconnect is host-initiated. Per-peer pause retains identity/bond and disables automatic retry, unlike Forget. Pause requests termination; capacity is not confirmed free until closing completes. Deselecting a destination does not disconnect it. Refresh/Reconnect explicitly removes the pause, so use it deliberately. Explicit output enrollment may pause an input to free capacity; resume deliberately when safe.

The [Tab5 touchpad and attached keyboard design](TAB5_TOUCHPAD_KEYBOARD.md) is a proposal for a local input source using this same pause and routing infrastructure. Source selection and radio pause are separate; the proposed mode offers explicit pause/retain-links choices on entry and never auto-resumes paused peers on exit. It is not part of the released firmware.

## Validation path

Pair keyboard and one host, then both hosts without mouse; verify independent keyboard subscriptions, benign typing and route transitions. Add mouse as fourth link, confirm relative input and both remote hosts, record active/peak links, HCI status, subscriptions, notifications and disconnect reasons. Test pause, refresh, resume, warm/cold boot, host sleep and range loss; do not confuse bond with readiness. Record capacity error, actual C6 firmware and host versions. Use [validation](VALIDATION.md), [radio source references](REFERENCES.md), and IDs SW-001–SW-012.
