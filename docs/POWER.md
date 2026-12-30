# Power, charging and battery service

Battery status is a reusable facility independent of the supplied dashboard. On supported Tab5 assemblies, software initializes the charger enable and samples the INA226; the compatible hardware charger remains responsible for charging regulation. The service exposes observation flags and a rough estimate, not a calibrated battery fuel gauge.

## Manufacturer battery reference

The [Tab5 specification profile](TAB5_SPECIFICATIONS.md) records the removable NP-F550 kit battery (7.4 V nominal, 2000 mAh, 14.8 Wh), and the manufacturer's approximately six-hour standard-use comparison: 50% brightness, Wi-Fi continuously active, background activity, 8.23 V initial voltage to 6.0 V shutdown. This is not a Control runtime measurement or the application's percentage calibration; the shipped brightness default is 100%, and a standalone Wi-Fi provider is not implemented. The standard C145 need not have a battery, whereas the K145 kit includes one. The current M5Stack product page states charging requires the device to be powered on and initialized; off-state charging is not a supported assumption. Confirm actual battery, charging behavior and board revision before drawing conclusions. The quoted end voltage is not an instruction to stress or discharge the pack.

## Charger initialization

The selected Tab5 board path uses IP2326 CHG_EN, second PI4IOE5V6408 expander (I2C 0x44) bit 7, active high. The firmware sets the pin direction before setting its level, clears only bit 7 of OUT_H_IM (0x07), and reads direction (0x03), output (0x05) and high-impedance registers. The other expander pins—for radio and USB power among others—must be preserved. Enable is performed at startup and after display initialization; monitor logs readback periodically. Register readback proves requested electrical configuration only; it does not prove battery charge current, thermal safety, off-state charging or pack health. Confirm exact schematic and supported battery before use.

## Live telemetry

`battery_start()` starts the monitor and initializes power history. The monitor uses the BSP's I2C bus, INA226 at 0x41, register 0 config, register 2 bus voltage (1.25 mV/bit) and signed register 1 shunt voltage. It restores continuous bus/shunt conversion if shutdown mode is detected. The selected board calibration uses a 5 mΩ shunt, signed battery current `-raw/2` mA; verify polarity and calibration against actual hardware. Positive current above 10 mA is interpreted as charging. Do not use a charger logic flag alone as proof current is flowing.

`battery_status_t` exposes:

| Field | Semantics |
| --- | --- |
| valid, mv | Valid measured bus voltage, in mV (read success and sane raw range) |
| percent_valid, percent | Voltage-based 2S estimate, only shown when valid and 6000–8400 mV |
| charge_known, charging | Valid current-derived observation and estimated charging state |
| current_ma | Signed measured current; interpret only when charge_known is true |

The monitor runs every three seconds outside the UI/radio task, publishes snapshots and provides serial diagnostics with raw readings, config and errors. Current and packed voltage/status are separate atomics; a custom consumer needing one tightly time-correlated sample should introduce an atomic snapshot/lock boundary and test it. Unknown or out-of-range values should show unavailable, not a plausible percentage. Voltage varies under load and charge.

The supplied dashboard shows an upper-right battery indicator and live current, Status details and a power history view. Any custom UI can render the same snapshot without reinitializing the INA226.

## Persistent history

The power monitor records valid samples and min/max voltage/current, counts and boot number; NVS namespace `powerhist` stores versioned bounded history. It retains 48 hourly/boot readings, saves on boot, at most once per hour thereafter and on explicit reset. History is associated with the running app ELF hash and starts fresh for a different image; recent extrema may not survive abrupt reset before the next persist. Uptime/boot count are not wall-clock timestamps. `power_history_format` returns a text summary and all retained readings subject to caller buffer size; reset is asynchronous and must be user confirmed. Avoid writing every three-second sample to internal flash.

Verify with a compatible pack and appropriate measurement, external supply on/off, charge/discharge direction, out-of-range and absent-battery display, current and charger readback, boot persistence and reset. Do not assume accuracy or charging with the device powered off. See HW-075 and the battery/charger parameter catalog families.
