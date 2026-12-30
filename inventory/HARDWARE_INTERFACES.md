# Pin, signal and variant research

These are research labels, not a verified electrical pinout. Use the [manufacturer pin map and schematic](https://docs.m5stack.com/en/core/Tab5?id=schematics) for the exact hardware revision; inspect routing, voltage, shared functions, signal direction and accessory behavior before connecting or changing anything.

## M5-Bus

- **SIG-001 — 1:** GND — Ground.
- **SIG-002 — 2:** G16 — GPIO.
- **SIG-003 — 3:** GND — Ground.
- **SIG-004 — 4:** G17 — PB_IN / GPIO as documented.
- **SIG-005 — 5:** GND — Ground.
- **SIG-006 — 6:** RST — Enable/reset; protected.
- **SIG-007 — 7:** G18 — SPI MOSI.
- **SIG-008 — 8:** G45 — GPIO.
- **SIG-009 — 9:** G19 — SPI MISO.
- **SIG-010 — 10:** G52 — PB_OUT / GPIO as documented.
- **SIG-011 — 11:** G5 — SPI SCK.
- **SIG-012 — 12:** 3V3 — 3.3 V power.
- **SIG-013 — 13:** G38 — RXD0.
- **SIG-014 — 14:** G37 — TXD0.
- **SIG-015 — 15:** G7 — PC_RX.
- **SIG-016 — 16:** G6 — PC_TX.
- **SIG-017 — 17:** G31 — Internal I2C SDA; shared.
- **SIG-018 — 18:** G32 — Internal I2C SCL; shared.
- **SIG-019 — 19:** G3 — GPIO.
- **SIG-020 — 20:** G4 — GPIO.
- **SIG-021 — 21:** G2 — GPIO.
- **SIG-022 — 22:** G48 — GPIO.
- **SIG-023 — 23:** G47 — GPIO.
- **SIG-024 — 24:** G35 — GPIO.
- **SIG-025 — 25:** HVIN — High-voltage input; inspect schematic.
- **SIG-026 — 26:** G51 — GPIO.
- **SIG-027 — 27:** HVIN — High-voltage input; inspect schematic.
- **SIG-028 — 28:** 5V — 5 V power; verify source and switching.
- **SIG-029 — 29:** HVIN — High-voltage input; inspect schematic.
- **SIG-030 — 30:** BAT — Battery-related power pin.

## Grove

- **SIG-031 — black:** GND — Ground.
- **SIG-032 — red:** 5V — Switched 5 V supply.
- **SIG-033 — yellow:** G53 — Signal; verify protocol and logic voltage.
- **SIG-034 — white:** G54 — Signal; verify protocol and logic voltage.

## RS485

- **SIG-035 — signal:** G21 — P4 receive.
- **SIG-036 — signal:** G20 — P4 transmit.
- **SIG-037 — signal:** G34 — Direction control.

## Shared I2C

- **SIG-038 — signal:** G31 — SDA; sensor, RTC, codecs, expanders and touch.
- **SIG-039 — signal:** G32 — SCL; sensor, RTC, codecs, expanders and touch.

## IO expander 1

- **SIG-040 — E1.P0:** RF_PTH — RF internal/external selection.
- **SIG-041 — E1.P1:** SPK_EN — Speaker amplifier enable.
- **SIG-042 — E1.P2:** EXT5V_EN — Expansion 5 V enable.
- **SIG-043 — E1.P4:** LCD_RST — Display reset; special electrical handling.
- **SIG-044 — E1.P5:** TP_RST — Touch reset.
- **SIG-045 — E1.P6:** CAM_RST — Camera reset.
- **SIG-046 — E1.P7:** HP_DET — Headphone detection.

## IO expander 2

- **SIG-047 — E2.P0:** WLAN_PWR_EN — Wireless power enable.
- **SIG-048 — E2.P3:** USB5V_EN — USB-A power enable.
- **SIG-049 — E2.P4:** PWROFF_PLUSE — Power-off pulse.
- **SIG-050 — E2.P5:** nCHG_QC_EN — Charging control; verify semantics.
- **SIG-051 — E2.P6:** CHG_STAT — Charging status.
- **SIG-052 — E2.P7:** CHG_EN — Charging enable; verify polarity.

