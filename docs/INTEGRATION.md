# Reusing Control in an original operating environment

The default image is directly usable as the Control interface. The source is a native kit of facilities. You can retain the supplied dashboard, integrate the service modules into your own application, or completely replace the dashboard at compile time. No second source tree or second firmware is needed. An existing image has no general runtime hide-UI command or loadable module ABI; a customized interface requires rebuilding and validation.

## Choose your integration depth

| Goal | Keep | Change |
| --- | --- | --- |
| Add a custom screen | Board startup, UI ownership, services, existing dashboard | Add a page or navigation action within the LVGL owner |
| Replace dashboard | Portable core, radio, power, settings, log, BSP, memory safeguards | Replace `ui.c` presentation and local adapter; update `app_main` and CMake only as necessary |
| Use just routing/decoding | `core/hid.*`, `core/router.*` | Supply your own event source and emission callback; no SDK needed |
| Integrate services into a larger shell | Existing board, input, power, persistence and log owners | Create a single composition root and custom presentation; add components incrementally |
| Headless or radio-disabled application | Only required facilities and validated board initialization | Replace display-first gating deliberately, supply pairing authority/user confirmation alternatives or disable radio, test startup and recovery |

### Startup contract

Read `main/main.c`: enable compatible charger through the shared BSP; initialize preferences; start display/backlight and LVGL memory pools; present boot options and dashboard; let first frame render; initialize logger; reapply verified charger configuration; start battery and radio. The shipped app stops startup after failed UI initialization. A replacement should preserve the useful hardware and memory checks, create its own display once, and make explicit whether failures prevent radio or other services. If no visible display is needed, split board initialization from presentation as a deliberate source change and validate all affected resources.

Keep pre-boot preferences available before BLE configuration, or explicitly select defaults. Don't call `switch_ble_start` twice. If your shell owns an already-started C6 transport, adapt its lifecycle before using this service; startup currently cycles C6 power and would disrupt other radio clients. No separate Wi-Fi service or universal shutdown interface is supplied.

### Consume the services

| Header | Public entry points | Behavior |
| --- | --- | --- |
| `ble.h` | `switch_ble_start`, `switch_command`, `switch_snapshot`, `switch_local_input` | Start once, enqueue intent, peek latest copied snapshot, drain local reports |
| `router.h` | `router_init`, `router_select`, `router_channels`, `router_input`, reset functions | Pure portable C; supply a report emission callback and maintain single owner |
| `hid.h` | `hid_parse`, `hid_decode` | Bounded parser; reject unsupported/malformed reports; do not persist input |
| `battery.h` | `battery_start`, `battery_status` | Start once after board setup; read flags, mV and signed mA |
| `power_history.h` | `power_history_format`, `power_history_request_reset` | Caller supplies text buffer; asynchronous reset, history owned by monitor |
| `settings.h` | `settings_init`, `settings_save`, `settings_save_route`, `settings_sd_acquire/release`, `settings_clear` | Validated startup options, serialized SD access, destructive clear only after confirmation |
| `system_log.h` | `system_log_init/add/text/clear/export/export_status` | Bounded events and asynchronous export; never log typed content, addresses, or passkeys |

For a custom UI, poll `switch_snapshot` from the UI's periodic callback, render separately from the transport, and enqueue a command on deliberate user action. For example, this is a call-site sketch, not a second application:

```c
switch_state_t snapshot;
if (switch_snapshot(&snapshot)) {
    /* Render selected, keyboard_ready, mouse_ready and peer/link state. */
}
if (!switch_command((command_t){.kind = CMD_SELECT, .a = 1u | 2u})) {
    /* Command queue full or service unavailable; show failure. */
}
battery_status_t power = battery_status();
/* Render power.percent only when power.percent_valid is true. */
```

The masks 1, 2, 4 represent local, first remote, second remote; the peer indices 0..3 are keyboard, mouse, first remote, second remote. A queue enqueue success is not operation success: read resulting snapshot. Local reports are destructive reads; one adapter drains the queue and dispatches to its focused input consumer; don't let parallel views compete. Ensure neutral state and recover from local queue overflow; the default local path is best effort. Treat passkey details as transient UI-only information.

### Build and acceptance

Register any replaced/new files in the IDF component CMakeLists. Keep the pinned dependencies initially, and if the UI changes fonts, buffers or drivers, remeasure heap/PSRAM and validate target startup. Never assume a new UI provides the reference's pairing and reset confirmations automatically. Test local/remote transitions, permissions, latency and power status with any custom presentation. Use [validation](VALIDATION.md) for staged acceptance.
