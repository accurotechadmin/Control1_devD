# Tab5 hardware and board components

Component-level reference candidates for Tab5 hardware research. The manufacturer specifies the family-level device; detailed part names, signals and inferred circuitry below require revision-matched schematics and physical identification. A pin or part listing conveys no permission to drive it. Proposed observables are diagnostic ideas, not recorded measurements or validated access. Confirm ST7121 versus ST7123 versus earlier configurations; never infer an assembly from an address alone.

The [manufacturer specification profile](../docs/TAB5_SPECIFICATIONS.md) supplies family-level specifications and their source differences, plus mappings from these catalog IDs to implemented Control providers. The entries below retain their candidate-check semantics and stable IDs.

## Compute

- **HW-001 — Main application SoC:** ESP32-P4NRW32 dual-core RISC-V. Presence: Standard, revision verify. Candidate check: Report chip revision and run bounded computation. Limit: Running code tests a subset; privileged for deeper checks.
- **HW-002 — Main CPU core 0:** ESP32-P4 high-performance core. Presence: SoC feature, runtime verify. Candidate check: Run bounded arithmetic task pinned to core if supported. Limit: Does not prove entire instruction set.
- **HW-003 — Main CPU core 1:** ESP32-P4 high-performance core. Presence: SoC feature, runtime verify. Candidate check: Run bounded arithmetic task pinned to core if supported. Limit: Requires scheduling and core-affinity access.
- **HW-004 — Low-power core:** ESP32-P4 low-power core. Presence: SoC feature, runtime verify. Candidate check: Run separate LP program and exchange result. Limit: Requires firmware support and separate image.
- **HW-005 — Internal working RAM:** SoC internal memory. Presence: Standard. Candidate check: Report free and minimum heap; test bounded allocation. Limit: Only free memory tested.
- **HW-006 — External PSRAM:** 32 MB octal PSRAM. Presence: Standard, actual size verify. Candidate check: Allocate bounded buffer; pattern write/read. Limit: Cannot test occupied memory; log tested bytes.
- **HW-007 — Program flash:** 16 MB external flash. Presence: Standard, actual part verify. Candidate check: Report size and verify designated readable region. Limit: Full erase/write requires isolated service environment.
- **HW-008 — Firmware partitions:** Flash partitions, layout firmware dependent. Presence: Firmware dependent. Candidate check: Display running image identity and available partition metadata. Limit: Never modify active partitions in ordinary tests.
- **HW-009 — Reset cause:** Power-on, software, watchdog or other SoC reasons. Presence: Runtime dependent. Candidate check: Display last recorded reset reason and boot count. Limit: Cause may be unavailable or ambiguous.
- **HW-010 — Task watchdog:** SoC and RTOS monitoring. Presence: Firmware dependent. Candidate check: Read health status; deliberate watchdog only in controlled mode. Limit: Intentional test can reset device.
- **HW-011 — Graphics acceleration:** P4 supported pixel processing resources. Presence: Silicon and driver dependent. Candidate check: Render selected patterns and measure completion. Limit: Does not isolate accelerator from software rendering.
- **HW-012 — Image signal processor:** P4 camera processing path. Presence: Silicon and driver dependent. Candidate check: Preview frames and report actual ISP mode. Limit: Camera stream alone does not isolate ISP.
- **HW-013 — DMA engines:** SoC peripheral data movement. Presence: Driver dependent. Candidate check: Report transfer errors during owned peripheral test. Limit: No independent health claim from successful transfer.
- **HW-014 — Clock and crystal circuitry:** Main processor oscillator and clock tree. Presence: Board revision verify. Candidate check: Check clocks indirectly via stable timing and startup. Limit: Electrical frequency and margin need instrument.

## Display

- **HW-015 — LCD panel:** 5 inch IPS TFT, 1280 x 720. Presence: Standard; panel variant verify. Candidate check: Show full-screen solid colors and grid; user checks defects. Limit: Visual pass is subjective; photometry requires meter.
- **HW-016 — Display controller ST7121:** Integrated display and touch controller. Presence: Variant; target variant, device unverified. Candidate check: Report configured or positively identified controller. Limit: Avoid resetting active display.
- **HW-017 — Display controller ST7123:** Integrated display and touch controller. Presence: Alternative hardware variant. Candidate check: Report detected or configured variant. Limit: Must not infer ST7121 from shared I2C address.
- **HW-018 — Display controller ILI9881C:** Earlier display controller. Presence: Older variant. Candidate check: Report configured variant and run display patterns. Limit: Verify exact board and driver revision.
- **HW-019 — MIPI DSI clock pair:** Dedicated LCD interface clock. Presence: Board standard, routing verify. Candidate check: Display moving pattern and report transmission errors. Limit: Individual lane integrity requires instrument.
- **HW-020 — MIPI DSI data lane 0:** Dedicated differential data pair. Presence: Board standard, routing verify. Candidate check: Display moving patterns and monitor driver errors. Limit: End-to-end result does not isolate lane.
- **HW-021 — MIPI DSI data lane 1:** Dedicated differential data pair. Presence: Board standard, routing verify. Candidate check: Display moving patterns and monitor driver errors. Limit: End-to-end result does not isolate lane.
- **HW-022 — LCD backlight:** Backlight and LED drive, GPIO22 control. Presence: Standard. Candidate check: Ramp brightness and return to prior value; user confirms. Limit: Luminance and uniformity need meter.
- **HW-023 — LCD reset control:** I/O expander E1.P4. Presence: Variant-specific electrical handling. Candidate check: Report owner state; controlled reset and recovery. Limit: ST7121/ST7123 reset requires documented release mode.
- **HW-024 — Display flex connector:** Panel and touch connection. Presence: Board standard. Candidate check: Inspect or evaluate display/touch end-to-end. Limit: Electrical connector test requires fixture.

## Touch

- **HW-025 — Touch controller ST7121:** I2C 0x55, integrated TDDI. Presence: Variant; target variant. Candidate check: Draw contacts; edge grid and multi-touch. Limit: Address alone cannot distinguish ST7121 and ST7123.
- **HW-026 — Touch controller ST7123:** I2C 0x55, integrated TDDI. Presence: Alternative variant. Candidate check: Draw contacts; edge grid and multi-touch. Limit: Capabilities and identification depend on driver.
- **HW-027 — Touch controller GT911:** I2C 0x14. Presence: Older display variant. Candidate check: Draw contacts and test corners and multi-touch. Limit: Verify actual configured address.
- **HW-028 — Touch interrupt:** GPIO23 TP_INT. Presence: Board standard, driver dependent. Candidate check: Display event count and compare with contact activity. Limit: Requires interrupt counters exposed by owner.
- **HW-029 — Touch reset control:** I/O expander E1.P5. Presence: Board standard, variant verify. Candidate check: Controlled release and recovery via input owner. Limit: May temporarily remove touch input.

## Camera

- **HW-030 — Camera imaging sensor:** M5Stack names SC2356; SC202CS driver compatible. Presence: Installed model verify. Candidate check: Preview and capture frame; report detected sensor and format. Limit: Compatible driver naming does not establish fitted part.
- **HW-031 — Camera optics:** Lens and camera module. Presence: Standard, exact module verify. Candidate check: Inspect live preview across near and far targets. Limit: Calibration needs controlled chart and lighting.
- **HW-032 — Camera CSI clock pair:** Dedicated differential CSI clock. Presence: Standard path. Candidate check: Capture frames and monitor errors. Limit: Requires fixture to isolate electrical lane.
- **HW-033 — Camera CSI data lane 0:** Dedicated differential CSI data pair. Presence: Standard path. Candidate check: Capture and compare frames. Limit: Frame success is path-level evidence.
- **HW-034 — Camera CSI data lane 1:** Dedicated differential CSI data pair. Presence: Standard path. Candidate check: Capture and monitor error counters. Limit: Confirm active lane count in configuration.
- **HW-035 — Camera control bus:** SCCB/I2C on GPIO31 and GPIO32. Presence: Standard path. Candidate check: Read sensor identity via camera owner. Limit: Identity may be shared by compatible parts.
- **HW-036 — Camera master clock:** GPIO36 CAM_MCLK. Presence: Board standard, operating mode verify. Candidate check: Capture using configured clock and report configuration. Limit: Frequency accuracy needs instrument.
- **HW-037 — Camera reset:** I/O expander E1.P6. Presence: Board standard. Candidate check: Controlled reset via camera service. Limit: Cannot reset another active client.
- **HW-038 — Camera power rails:** Camera analog, I/O and digital regulators. Presence: Schematic revision verify. Candidate check: Run capture path; measure rails with appropriate instrument. Limit: Do not assume app can read individual rail voltages.

## Audio

- **HW-039 — Microphone 1:** One of two onboard microphones. Presence: Standard, channel mapping verify. Candidate check: Show level and record temporary sample. Limit: Independent channels require driver routing.
- **HW-040 — Microphone 2:** Second onboard microphone. Presence: Standard, channel mapping verify. Candidate check: Show level and record temporary sample. Limit: Physical channel mapping must be validated.
- **HW-041 — Microphone front end:** ES7210, I2C 0x40. Presence: Standard. Candidate check: Report initialized status and capture channel levels. Limit: AEC is a system function; do not assume IC alone provides it.
- **HW-042 — Audio playback codec:** ES8388, I2C 0x10. Presence: Standard. Candidate check: Play samples and report codec configuration. Limit: Playback does not test every codec path.
- **HW-043 — Audio serial clock:** I2S SCLK GPIO27. Presence: Standard. Candidate check: Playback and capture path with error counters. Limit: Instrument required for waveform verification.
- **HW-044 — Audio word clock:** I2S LRCK GPIO29. Presence: Standard. Candidate check: Capture and play at supported sample rates. Limit: Physical clock requires instrument.
- **HW-045 — Audio master clock:** I2S MCLK GPIO30. Presence: Standard. Candidate check: Report configured clock and exercise audio. Limit: Physical clock requires instrument.
- **HW-046 — Playback serial data:** GPIO26 to ES8388. Presence: Standard. Candidate check: Play tone and user-confirm output. Limit: End-to-end path result.
- **HW-047 — Capture serial data:** GPIO28 from ES7210. Presence: Standard. Candidate check: Record and inspect sample activity. Limit: End-to-end path result.
- **HW-048 — Speaker amplifier:** NS4150B, enabled by E1.P1. Presence: Standard. Candidate check: Play bounded-volume tone and user confirms. Limit: Cannot distinguish amp and speaker failures from listening alone.
- **HW-049 — Speaker transducer:** 1 W 8 ohm speaker. Presence: Standard. Candidate check: Play short samples; ask about distortion and audibility. Limit: Calibrated response requires acoustical instrument.
- **HW-050 — Headphone output left:** 3.5 mm jack left channel. Presence: Standard. Candidate check: Play left channel sample. Limit: Requires headphones or audio analyzer.
- **HW-051 — Headphone output right:** 3.5 mm jack right channel. Presence: Standard. Candidate check: Play right channel sample. Limit: Requires headphones or audio analyzer.
- **HW-052 — Headphone plug detect:** I/O expander E1.P7 HP_DET. Presence: Standard. Candidate check: Display insertion/removal state. Limit: Detection does not test audio contacts.
- **HW-053 — Headset microphone input:** Schematic MIC_P connection to jack; validate routing. Presence: Schematic shown; capability uncertain. Candidate check: Detect supported input and record only if wired and driver supports. Limit: TRRS compatibility and usable route not established.
- **HW-054 — Audio analog power and ground:** Dedicated audio supply and analog ground. Presence: Schematic revision verify. Candidate check: Check audio path and measure supply. Limit: Do not expose raw rail switching to app.

## Sensors

- **HW-055 — Accelerometer X:** BMI270 6-axis IMU I2C 0x68. Presence: Standard. Candidate check: Show signed acceleration, units and freshness; rotate device. Limit: Calibration needs reference.
- **HW-056 — Accelerometer Y:** BMI270 6-axis IMU. Presence: Standard. Candidate check: Show signed acceleration and guide six-position test. Limit: Axis orientation must match board revision.
- **HW-057 — Accelerometer Z:** BMI270 6-axis IMU. Presence: Standard. Candidate check: Show gravity response and stability. Limit: Calibration needs reference.
- **HW-058 — Gyroscope X:** BMI270 6-axis IMU. Presence: Standard. Candidate check: Show angular velocity while rotating and at rest. Limit: Units and sample rate must be explicit.
- **HW-059 — Gyroscope Y:** BMI270 6-axis IMU. Presence: Standard. Candidate check: Show angular velocity while rotating and at rest. Limit: Reference needed for accuracy.
- **HW-060 — Gyroscope Z:** BMI270 6-axis IMU. Presence: Standard. Candidate check: Show angular velocity while rotating and at rest. Limit: Reference needed for accuracy.
- **HW-061 — IMU interrupt:** BMI270 interrupt to wake control. Presence: Standard, firmware path verify. Candidate check: Count motion interrupts and test wake separately. Limit: Interrupt count does not prove power-off wake.
- **HW-062 — Magnetometer / compass:** Not listed as built-in by M5Stack. Presence: Not established; external only if attached. Candidate check: Test known attached sensor only. Limit: Do not present as onboard BMI270 feature.
- **HW-063 — Ambient light sensor:** Not listed as built-in by M5Stack. Presence: Not established. Candidate check: Test known attached sensor only. Limit: No automatic brightness claim without identified sensor.

## Time

- **HW-064 — RTC clock:** RX8130CE I2C 0x32. Presence: Standard. Candidate check: Read time, validity and compare against reference. Limit: Time accuracy and drift need long reference test.
- **HW-065 — RTC alarm output:** RX8130CE interrupt output. Presence: Standard. Candidate check: Schedule short alarm and report event. Limit: Sleep/wake mode needs separate controlled test.
- **HW-066 — RTC backup capacitor:** 70000 microfarad 3.3 V supercapacitor per product specification. Presence: Standard; actual value verify. Candidate check: Record RTC; powered-off retention and compare after restart. Limit: Does not measure actual capacitance.
- **HW-067 — RTC backup circuit:** RTC backup supply and charging circuitry. Presence: Schematic revision verify. Candidate check: Measure backup rail and retention with approved instrument. Limit: No direct independent app read established.
- **HW-068 — System monotonic clock:** Runtime counter, distinct from RTC. Presence: Firmware feature. Candidate check: Compare elapsed timers and report drift in session. Limit: Does not validate wall clock.

## Power

- **HW-069 — Battery pack:** NP-F550 7.4 V 2000 mAh supplied with K145 kit. Presence: Optional for C145, included K145. Candidate check: Report measured power; inspect and timed discharge test. Limit: No inferred percentage without validated model.
- **HW-070 — Battery contacts:** Removable battery contact and latch assembly. Presence: Standard receptacle; battery optional. Candidate check: Inspect powered off; check stable readings with pack. Limit: Meter and physical inspection required.
- **HW-071 — Battery voltage monitor:** INA226 bus voltage I2C 0x41. Presence: Standard. Candidate check: Show voltage, units and freshness. Limit: Validate circuit measurement point and calibration.
- **HW-072 — Battery current monitor:** INA226 shunt current. Presence: Standard. Candidate check: Show current and configured sign convention. Limit: Compare against meter before claiming accuracy.
- **HW-073 — Battery shunt resistor:** INA226 current-sense shunt. Presence: Schematic revision verify. Candidate check: Compare measured current to reference load. Limit: App cannot independently validate resistor value.
- **HW-074 — Charging controller:** IP2326. Presence: Standard. Candidate check: Observe reported charge status while source attached. Limit: Status alone does not validate charge profile.
- **HW-075 — Charge enable signal:** E2.P7 CHG_EN. Presence: Standard, actual polarity verify. Candidate check: Report owner state and controlled enable where supported. Limit: Never expose arbitrary charging control.
- **HW-076 — Charge status signal:** E2.P6 CHG_STAT. Presence: Standard. Candidate check: Observe status transition with approved battery and supply. Limit: Map raw state to validated circuit truth table.
- **HW-077 — Charge protocol control:** E2.P5 nCHG_QC_EN. Presence: Standard, exact function verify. Candidate check: Display supported owner state. Limit: Do not change negotiation without electrical design review.
- **HW-078 — Buck-boost power converter:** MP4560. Presence: Standard per manufacturer. Candidate check: Measure input/output regulation with suitable equipment. Limit: Working device only indirectly tests regulator.
- **HW-079 — USB input power path:** USB-C input and associated selection circuitry. Presence: Standard. Candidate check: Show external power status and compare with source attached. Limit: Precise power-path verification needs meter.
- **HW-080 — External power input path:** RS485 connector power input per manufacturer spec. Presence: Board wiring and supply rating verify. Candidate check: Observe system power from appropriate external source. Limit: Check exact pinout and 6–24 V rating before use.
- **HW-081 — System 3.3 V supply:** Processor and peripheral supply regulation. Presence: Schematic revision verify. Candidate check: Measure under load with reference instrument. Limit: Software may not expose voltage telemetry.
- **HW-082 — Internal 5 V rail:** System 5 V supply and switching. Presence: Schematic revision verify. Candidate check: Measure rail under controlled load. Limit: No direct telemetry established.
- **HW-083 — Expansion switched 5 V:** E1.P2 EXT5V_EN; powers documented expansion ports. Presence: Standard, owner state verify. Candidate check: Use known accessory and observe power state. Limit: Avoid toggling while external device active.
- **HW-084 — USB-A switched 5 V:** E2.P3 USB5V_EN. Presence: Standard. Candidate check: Operate supported peripheral; use USB meter for rail. Limit: Protected by USB host owner.
- **HW-085 — C6 switched power:** E2.P0 WLAN_PWR_EN. Presence: Standard. Candidate check: Read radio service state; controlled restart via owner. Limit: Restart disconnects radio sessions.
- **HW-086 — Device power-off pulse:** E2.P4 PWROFF_PLUSE. Presence: Standard. Candidate check: Guided power-off and next-boot verification. Limit: Disruptive; separate explicit action.
- **HW-087 — Power/wake controller:** PMS150G-U06 custom programmed device. Presence: Schematic revision verify. Candidate check: Exercise documented power button and wake paths. Limit: App cannot inspect complete custom controller behavior.
- **HW-088 — Power button:** On/off and download-mode button. Presence: Standard. Candidate check: Guide short press and separately controlled power-cycle. Limit: Direct event visibility is firmware-dependent.
- **HW-089 — Internal status LED:** Green indicator described in download-mode procedure. Presence: Board visibility and control verify. Candidate check: User observes indicator during guided mode. Limit: No independent app-controlled LED API established.

## Radio

- **HW-090 — Wireless coprocessor:** ESP32-C6-MINI-1U. Presence: Standard. Candidate check: Report hosted link, firmware and availability. Limit: Hardware presence does not imply every protocol enabled.
- **HW-091 — P4-C6 SDIO data 0:** GPIO11 SDIO2_D0. Presence: Standard. Candidate check: Exercise hosted traffic and monitor link errors. Limit: Cannot isolate lane from software path.
- **HW-092 — P4-C6 SDIO data 1:** GPIO10 SDIO2_D1. Presence: Standard. Candidate check: Exercise hosted traffic and monitor link errors. Limit: Active bus width must be verified.
- **HW-093 — P4-C6 SDIO data 2:** GPIO9 SDIO2_D2. Presence: Standard. Candidate check: Exercise hosted traffic and monitor link errors. Limit: Active bus width must be verified.
- **HW-094 — P4-C6 SDIO data 3:** GPIO8 SDIO2_D3. Presence: Standard. Candidate check: Exercise hosted traffic and monitor link errors. Limit: Active bus width must be verified.
- **HW-095 — P4-C6 SDIO command:** GPIO13 SDIO2_CMD. Presence: Standard. Candidate check: Initialize hosted connection and report errors. Limit: End-to-end evidence only.
- **HW-096 — P4-C6 SDIO clock:** GPIO12 SDIO2_CK. Presence: Standard. Candidate check: Exercise hosted connection. Limit: Clock waveform needs instrument.
- **HW-097 — C6 reset line:** GPIO15 RESET. Presence: Standard. Candidate check: Controlled radio restart via owner. Limit: Interrupts active connections.
- **HW-098 — C6 interrupt/control line:** GPIO14 IO2. Presence: Standard. Candidate check: Report hosted-link state and interrupt errors if exposed. Limit: Do not manipulate shared pin directly.
- **HW-099 — Wi-Fi receiver and transmitter:** 2.4 GHz Wi-Fi capability. Presence: Hardware standard; stack dependent. Candidate check: Scan; connect to known access point; exchange data. Limit: Calibrated RF test requires instruments.
- **HW-100 — Bluetooth radio functions:** ESP32-C6 radio; hosted roles firmware dependent. Presence: Hardware capability; support unverified. Candidate check: Scan, pair and exchange data with known peer if supported. Limit: Do not infer Bluetooth support from silicon alone.
- **HW-101 — IEEE 802.15.4 radio:** Thread/Zigbee capability listed. Presence: Hardware capability; stack unverified. Candidate check: Exchange messages with known peer when supported. Limit: Hosted firmware and coexistence must be established.
- **HW-102 — Internal antenna:** Onboard 3D antenna. Presence: Standard, revision verify. Candidate check: Compare reception with known access point. Limit: Signal strength is not antenna efficiency.
- **HW-103 — RF antenna switch:** E1.P0 internal/external path select. Presence: Standard, exact path verify. Candidate check: Compare same known peer on supported path. Limit: External path requires suitable connected antenna.
- **HW-104 — External Wi-Fi antenna connector:** MMCX connector per specification. Presence: Standard, inspect board. Candidate check: Test known antenna with supported path. Limit: Manufacturer text also says SMA; verify connector physically.
- **HW-105 — Second external antenna connector:** Second MMCX interface in specification. Presence: Standard, routing verify. Candidate check: Inspect and trace schematic and fitted hardware. Limit: Do not assume it is a second Wi-Fi channel.
- **HW-106 — C6 programming service header:** Reserved internal download interface. Presence: Schematic and revision verify. Candidate check: Inspect header; controlled service procedure. Limit: Not an ordinary user app feature.

## Storage

- **HW-107 — microSD socket:** microSD card connector. Presence: Standard; card optional. Candidate check: Detect compatible selected card and report metadata. Limit: No automatic format or destructive action.
- **HW-108 — microSD data 0:** GPIO39 DAT0 / SPI MISO. Presence: Standard. Candidate check: Read known file; report controller mode. Limit: End-to-end test does not isolate contact.
- **HW-109 — microSD data 1:** GPIO40 DAT1. Presence: Standard. Candidate check: Test 4-bit mode if configured. Limit: May be unused in SPI or 1-bit mode.
- **HW-110 — microSD data 2:** GPIO41 DAT2. Presence: Standard. Candidate check: Test 4-bit mode if configured. Limit: May be unused in SPI or 1-bit mode.
- **HW-111 — microSD data 3 / chip select:** GPIO42 DAT3 or SPI CS. Presence: Standard. Candidate check: Mount and exercise selected mode. Limit: No independent electrical isolation.
- **HW-112 — microSD clock:** GPIO43 CLK / SCK. Presence: Standard. Candidate check: Read selected data and report transport errors. Limit: Electrical waveform requires instrument.
- **HW-113 — microSD command:** GPIO44 CMD / SPI MOSI. Presence: Standard. Candidate check: Perform read and authorized temporary-file write. Limit: Do not hot-swap unless provider supports it.
- **HW-114 — Card presence / write protect detection:** Socket and firmware-dependent signals. Presence: Unverified. Candidate check: Report status only when a real signal or reliable probe exists. Limit: Do not assume dedicated detect pin.

## USB

- **HW-115 — USB-C connector:** USB-C device and charging input. Presence: Standard. Candidate check: Check data function and charging separately. Limit: Connector alone does not establish host support.
- **HW-116 — USB-C data path:** USB 2.0 device / board-specific bridge routing. Presence: Revision and driver verify. Candidate check: Exchange data with a known computer through exposed function. Limit: Do not assume arbitrary USB role or direct SoC connection.
- **HW-117 — USB-A connector:** USB host connector. Presence: Standard. Candidate check: Enumerate supported keyboard or mouse. Limit: Only proves exercised device and host class.
- **HW-118 — USB-A data pair:** USB host data lines. Presence: Standard. Candidate check: Enumerate and exchange data with known accessory. Limit: Electrical verification needs USB analyzer.
- **HW-119 — Internal USB connector:** MX1.25-4P port. Presence: Standard, routing verify. Candidate check: Enumerate documented supported accessory. Limit: Verify power, pinout and host role.
- **HW-120 — USB data protection:** ESD/EMI protection devices on USB paths. Presence: Schematic revision verify. Candidate check: Inspect and instrument test when necessary. Limit: End-to-end operation does not prove ESD protection.
- **HW-121 — USB serial / debug path:** Board-specific conversion and programming connections. Presence: Board revision and firmware verify. Candidate check: Connect to computer and identify available interface. Limit: Exact bridge, routing and flashing behavior require schematic and device verification.

## Wired

- **HW-122 — RS485 transceiver:** SIT3088. Presence: Standard. Candidate check: Exchange known frames with compatible peer. Limit: Known peer and correct wiring required.
- **HW-123 — RS485 receive control:** GPIO21 RX. Presence: Standard. Candidate check: Receive known frames and report framing errors. Limit: Confirm actual serial configuration.
- **HW-124 — RS485 transmit control:** GPIO20 TX. Presence: Standard. Candidate check: Transmit known frames to known peer. Limit: Requires compatible peer or fixture.
- **HW-125 — RS485 direction control:** GPIO34 DIR. Presence: Standard. Candidate check: Exercise request and response turnaround. Limit: Drive only through owner.
- **HW-126 — RS485 A and B lines:** Differential bus terminals. Presence: Standard. Candidate check: Communicate with known peer using verified wiring. Limit: Do not drive arbitrary live industrial systems.
- **HW-127 — RS485 termination resistor:** 120 ohm physical switch. Presence: Standard, switch position inspect. Candidate check: Record user-observed setting; measure powered-down if qualified. Limit: No software sensing documented.
- **HW-128 — RS485 input protection:** Protection and power interface circuitry. Presence: Schematic revision verify. Candidate check: Inspect and measure with appropriate equipment. Limit: App cannot prove surge protection.

## Expansion

- **HW-129 — Grove port ground:** HY2.0-4P black GND. Presence: Standard. Candidate check: Exercise known device and measure if required. Limit: Verify pin order against board markings.
- **HW-130 — Grove port 5 V:** HY2.0-4P red 5 V. Presence: Standard, switched. Candidate check: Power known supported module. Limit: Power state under owner control.
- **HW-131 — Grove signal G53:** HY2.0-4P yellow. Presence: Standard. Candidate check: Exchange data with known peripheral. Limit: Configure only verified voltage and function.
- **HW-132 — Grove signal G54:** HY2.0-4P white. Presence: Standard. Candidate check: Exchange data with known peripheral. Limit: Configure only verified voltage and function.
- **HW-133 — Rear M5-Bus connector:** 30-pin expansion connector. Presence: Standard. Candidate check: Identify supported attached module. Limit: Each pin requires suitable fixture for independent test.
- **HW-134 — Side Ext.Port connector:** 2.54 mm 10-pin header. Presence: Standard. Candidate check: Exercise known supported keyboard or module. Limit: Exact pin map and allowed power must be verified.
- **HW-135 — Stamp expansion pads:** Reserved module pads. Presence: Standard; module absent unless fitted. Candidate check: Inspect or test known fitted module. Limit: Do not claim cellular or LoRa hardware installed.
- **HW-136 — Internal I2C SDA:** GPIO31 shared bus. Presence: Standard. Candidate check: Show errors and status from known device owners. Limit: Avoid blind scan of active bus.
- **HW-137 — Internal I2C SCL:** GPIO32 shared bus. Presence: Standard. Candidate check: Show errors and status from known device owners. Limit: Avoid reinitializing shared bus from app.
- **HW-138 — I/O expander 1:** PI4IOE5V6408 I2C 0x43. Presence: Standard. Candidate check: Report safely exposed input and output states. Limit: Reset and power lines belong to owners.
- **HW-139 — I/O expander 2:** PI4IOE5V6408 I2C 0x44. Presence: Standard. Candidate check: Report safely exposed charge and power signals. Limit: Avoid raw writes to protected pins.
- **HW-140 — GPIO and SPI expansion signals:** M5-Bus pins; consult revision-matched pin mapping. Presence: Standard but multiplexed. Candidate check: Use approved loopback fixture and safe pin ownership. Limit: Shared functions and electrical levels require verification.
- **HW-141 — Expansion HVIN and BAT pins:** M5-Bus power pins. Presence: Standard, voltage source verify. Candidate check: Measure with qualified fixture. Limit: Never present as general-purpose GPIO.

## Optional

- **HW-142 — Tab5 keyboard controller:** STM32F030C8T6 I2C 0x6D. Presence: Optional accessory. Candidate check: Identify supported keyboard and event stream. Limit: Do not assume connected to every Tab5.
- **HW-143 — Keyboard matrix:** 70 keys, 14 x 5 matrix. Presence: Optional accessory. Candidate check: Highlight every key-down and key-up; test chords. Limit: Different layouts or firmware may differ.
- **HW-144 — Keyboard RGB LED 1:** WS2812E-1313. Presence: Optional accessory. Candidate check: Cycle supported colors and confirm visually. Limit: LED control requires accessory API.
- **HW-145 — Keyboard RGB LED 2:** WS2812E-1313. Presence: Optional accessory. Candidate check: Cycle supported colors and confirm visually. Limit: LED control requires accessory API.
- **HW-146 — External USB keyboard:** USB HID peripheral. Presence: User supplied. Candidate check: Display individual key and modifier events. Limit: USB host and HID support required.
- **HW-147 — External USB mouse:** USB HID peripheral. Presence: User supplied. Candidate check: Display movement, buttons and wheel. Limit: USB host and HID support required.
- **HW-148 — Bluetooth input device:** Keyboard or pointer. Presence: User supplied; stack dependent. Candidate check: Pair with consent and visualize events. Limit: Radio firmware and supported roles required.
- **HW-149 — MicroSD card:** Removable storage media. Presence: User supplied. Candidate check: Read metadata and authorized temporary file test. Limit: Card and slot are separate diagnosis targets.
- **HW-150 — Headphones or headset:** 3.5 mm external accessory. Presence: User supplied. Candidate check: Identify left/right sound and plug detect. Limit: Headset mic support unverified.

## Mechanical

- **HW-151 — Enclosure:** Case and structural frame. Presence: Standard. Candidate check: Inspect cracks, loose parts and fit. Limit: Not measurable through app.
- **HW-152 — Display glass:** Touch surface and cover. Presence: Standard. Candidate check: Inspect scratches, cracks and contamination. Limit: Touch test is separate.
- **HW-153 — Camera window:** Optical opening. Presence: Standard. Candidate check: Inspect for obstruction and damage. Limit: Image test is separate.
- **HW-154 — Tripod mounting nut:** 1/4 inch-20. Presence: Standard. Candidate check: Inspect threads and fit compatible mounting hardware. Limit: Do not force mounting hardware.
- **HW-155 — Battery latch and rails:** Mechanical removable battery fitting. Presence: Standard receptacle. Candidate check: Inspect latch, rails and contacts powered down. Limit: Battery may be absent.

