# Application and service idea catalog

A broad starting menu of possible single-purpose applications and reusable services. A label is not a product commitment; multiple ideas may be combined or implemented independently. Hardware, network, data, permissions and licenses must be assessed first. Instruments may require dedicated external measurement hardware; radio capability is not an SDR; location and environmental readings may require external sensors. Application capabilities below are investigation targets, not installed features.

## Core

- **APP-01-01 — Home:** Universal launcher and favorites. Candidate capabilities: display, touch, storage.
- **APP-01-02 — Shell:** Declarative app host and navigation. Candidate capabilities: display, touch, storage.
- **APP-01-03 — Runtime:** Lifecycle and bounded execution services. Candidate capabilities: display, touch, storage.
- **APP-01-04 — Packages:** Install inspect and remove app packages. Candidate capabilities: display, touch, storage.
- **APP-01-05 — Update:** Verified upgrades and version checks. Candidate capabilities: display, touch, storage.
- **APP-01-06 — Settings:** Shared device and app preferences. Candidate capabilities: display, touch, storage.
- **APP-01-07 — Profiles:** Named configurations and user preferences. Candidate capabilities: display, touch, storage.
- **APP-01-08 — Permissions:** Capability requests and access decisions. Candidate capabilities: display, touch, storage.
- **APP-01-09 — Recovery:** Backup restore and safe boot. Candidate capabilities: display, touch, storage.
- **APP-01-10 — Services:** Shared service coordination. Candidate capabilities: display, touch, storage.
- **APP-01-11 — Resource Broker:** Exclusive hardware leases and budgets. Candidate capabilities: display, touch, storage.
- **APP-01-12 — Session Manager:** Resume and terminate application sessions. Candidate capabilities: display, touch, storage.
- **APP-01-13 — Workspace hub:** Hub host, core apps, shared services, radio scope/BLE HID, Port/Chrome, mounted drives, dual firmware and encrypted backup. Candidate capabilities: display, touch, storage, clock, radio.wifi, i2c, usb, imu, audio, camera.
- **APP-01-14 — Sensor analysis:** SD-first delivery pace, scored motion/stop evidence and operator revision journal; shared sensor workbench, web and Studio Radio. Candidate capabilities: display, touch, imu, storage, radio.wifi, camera, audio, clock.
- **APP-01-15 — Activity timeline:** Manual activity/day analysis, fresh shared IMU feed, typed sensor/audio/photo evidence with event context. Candidate capabilities: display, touch, storage, clock, imu, camera, audio, radio.wifi.
- **APP-01-16 — Text editor:** Documents, revisioned annotations, shared sensor/audio/photo evidence references and excerpts. Candidate capabilities: display, touch, storage, camera, imu, audio, clock, radio.wifi.
- **APP-01-17 — Files:** Local, microSD, USB-A FAT/exFAT import and Port Android drives, verified copies, library and media handoffs. Candidate capabilities: display, touch, storage, camera.
- **APP-01-18 — Photo workspace:** Native still camera, explicit shared sensor-picker consent, JPEG gallery and context receipts. Candidate capabilities: display, touch, storage, camera, i2c.

## Hardware

- **APP-02-01 — Hardware Explorer:** Inventory and capability detection. Candidate capabilities: display, touch.
- **APP-02-02 — Processor Manager:** P4 and C6 diagnostics. Candidate capabilities: display, touch.
- **APP-02-03 — GPIO Studio:** Safe exposed pin configuration. Candidate capabilities: display, touch, gpio.
- **APP-02-04 — Bus Manager:** I2C SPI and UART ownership. Candidate capabilities: display, touch.
- **APP-02-05 — USB Manager:** Host and peripheral enumeration. Candidate capabilities: display, touch, usb.
- **APP-02-06 — Expansion Manager:** Discover and configure add-on modules. Candidate capabilities: display, touch.
- **APP-02-07 — Power Manager:** Battery and charging status. Candidate capabilities: display, touch.
- **APP-02-08 — Display Manager:** Panel and backlight settings. Candidate capabilities: display, touch.
- **APP-02-09 — Touch Studio:** Touch calibration and gesture diagnostics. Candidate capabilities: display, touch.
- **APP-02-10 — Hardware Diagnostics:** Non-destructive component tests. Candidate capabilities: display, touch.
- **APP-02-11 — Board Profiles:** Revision and pin mapping registry. Candidate capabilities: display, touch.
- **APP-02-12 — Thermal Monitor:** Available temperature and load observations. Candidate capabilities: display, touch.

## Radio

- **APP-03-01 — Radio Survey:** Protocol-level BLE and Wi-Fi observations. Candidate capabilities: radio.ble, radio.wifi.
- **APP-03-02 — Radio Monitor:** Repeated labeled radio surveys. Candidate capabilities: radio.ble, radio.wifi.
- **APP-03-03 — Radio Signals:** Inspect session-local signal observations. Candidate capabilities: radio.ble, radio.wifi.
- **APP-03-04 — Radio Neighborhood:** Organize pinned signal observations. Candidate capabilities: radio.ble, radio.wifi.
- **APP-03-05 — Radio History:** Review recorded radio sessions. Candidate capabilities: radio.ble, radio.wifi.
- **APP-03-06 — Radio Spectrum:** Display measured RF energy with a supported receiver. Candidate capabilities: radio.ble, radio.wifi, external.rf.
- **APP-03-07 — Radio Laboratory:** Compare controlled RF experiments. Candidate capabilities: radio.ble, radio.wifi.
- **APP-03-08 — Radio Classifier:** Classify observed signal features with uncertainty. Candidate capabilities: radio.ble, radio.wifi.
- **APP-03-09 — Radio Recorder:** Persist measurement and observation records. Candidate capabilities: radio.ble, radio.wifi.
- **APP-03-10 — Radio Observatory:** Long-duration aggregate studies. Candidate capabilities: radio.ble, radio.wifi.
- **APP-03-11 — Radio Calibration:** Receiver reference and measurement uncertainty. Candidate capabilities: radio.ble, radio.wifi, external.rf.
- **APP-03-12 — Radio Compare:** Compare compatible radio observation sessions. Candidate capabilities: radio.ble, radio.wifi.

## Connect

- **APP-04-01 — Wireless input discovery:** Discover compatible wireless keyboards. Candidate capabilities: radio.ble, radio.wifi.
- **APP-04-02 — Bluetooth Manager:** Manage supported Bluetooth devices. Candidate capabilities: radio.ble, radio.wifi.
- **APP-04-03 — Wi-Fi Manager:** Configure authorized network connections. Candidate capabilities: radio.ble, radio.wifi.
- **APP-04-04 — Network Explorer:** Discover devices on authorized networks. Candidate capabilities: radio.ble, radio.wifi.
- **APP-04-05 — Mesh Manager:** Manage supported mesh topology. Candidate capabilities: radio.ble, radio.wifi.
- **APP-04-06 — Thread Explorer:** Inspect supported Thread networks. Candidate capabilities: radio.ble, radio.wifi.
- **APP-04-07 — Zigbee Explorer:** Manage compatible Zigbee devices. Candidate capabilities: radio.ble, radio.wifi.
- **APP-04-08 — LoRa Messenger:** Long-range messages through an add-on radio. Candidate capabilities: radio.ble, radio.wifi, external.rf.
- **APP-04-09 — Serial Bridge:** Bridge authorized serial interfaces. Candidate capabilities: radio.ble, radio.wifi, uart.
- **APP-04-10 — Device Bridge:** Integrate documented peripherals. Candidate capabilities: radio.ble, radio.wifi.
- **APP-04-11 — USB HID Console:** Inspect and use supported local input devices. Candidate capabilities: radio.ble, radio.wifi, usb.
- **APP-04-12 — Connection Diagnostics:** Explain link and protocol failures. Candidate capabilities: radio.ble, radio.wifi.

## Instruments

- **APP-05-01 — Oscilloscope:** View acquired electrical waveforms. Candidate capabilities: display, touch, external.instrument.
- **APP-05-02 — Logic Analyzer:** Inspect digital timing with suitable hardware. Candidate capabilities: display, touch, external.instrument.
- **APP-05-03 — Multimeter:** Read supported external electrical measurements. Candidate capabilities: display, touch, external.instrument.
- **APP-05-04 — Frequency Counter:** Measure frequency using appropriate inputs. Candidate capabilities: display, touch, external.instrument.
- **APP-05-05 — Signal Generator:** Generate controlled bench test signals. Candidate capabilities: display, touch, external.instrument.
- **APP-05-06 — Spectrum Analyzer:** Analyze acquired frequency-domain samples. Candidate capabilities: display, touch, external.instrument.
- **APP-05-07 — Audio Analyzer:** Measure audio waveforms and spectra. Candidate capabilities: display, touch, audio.
- **APP-05-08 — Environmental Lab:** Measure environmental sensor readings. Candidate capabilities: display, touch, external.sensor.
- **APP-05-09 — Calibration Studio:** Record reference and calibration evidence. Candidate capabilities: display, touch, external.instrument.
- **APP-05-10 — Experiment Designer:** Plan repeatable controlled tests. Candidate capabilities: display, touch.
- **APP-05-11 — Measurement Uncertainty:** Calculate and record error budgets. Candidate capabilities: display, touch.
- **APP-05-12 — Instrument Dashboard:** Combine compatible instrument readings. Candidate capabilities: display, touch.

## Electronics

- **APP-06-01 — Component Library:** Browse component references. Candidate capabilities: display, touch.
- **APP-06-02 — Pinout Explorer:** Review board and connector pin maps. Candidate capabilities: display, touch.
- **APP-06-03 — Circuit Calculator:** Calculate common circuit quantities. Candidate capabilities: display, touch.
- **APP-06-04 — I2C Explorer:** Inspect authorized local I2C bus devices. Candidate capabilities: display, touch, i2c.
- **APP-06-05 — UART Laboratory:** Test documented serial links. Candidate capabilities: display, touch, uart.
- **APP-06-06 — SPI Laboratory:** Test compatible SPI peripherals. Candidate capabilities: display, touch, spi.
- **APP-06-07 — Protocol Viewer:** Inspect supported digital protocol records. Candidate capabilities: display, touch.
- **APP-06-08 — Circuit Notebook:** Document bench experiments. Candidate capabilities: display, touch.
- **APP-06-09 — Sensor Studio:** Configure and evaluate sensors. Candidate capabilities: display, touch, external.sensor.
- **APP-06-10 — Bench Controller:** Coordinate compatible bench instruments. Candidate capabilities: display, touch, external.instrument.
- **APP-06-11 — Power Budget:** Calculate and compare current demands. Candidate capabilities: display, touch.
- **APP-06-12 — Parts Inventory:** Track electronic components and substitutions. Candidate capabilities: display, touch.

## Data

- **APP-07-01 — Data Explorer:** Browse datasets and records. Candidate capabilities: storage.
- **APP-07-02 — Data Recorder:** Persist typed observations. Candidate capabilities: storage.
- **APP-07-03 — Data Analyzer:** Compute descriptive statistics. Candidate capabilities: storage.
- **APP-07-04 — Data Visualizer:** Display interactive charts. Candidate capabilities: storage.
- **APP-07-05 — Data Import:** Validate supported input data. Candidate capabilities: storage.
- **APP-07-06 — Data Export:** Produce interoperable files. Candidate capabilities: storage.
- **APP-07-07 — Data Catalog:** Register datasets and provenance. Candidate capabilities: storage.
- **APP-07-08 — Data Correlator:** Compare time-aligned measurements. Candidate capabilities: storage.
- **APP-07-09 — Data Timeline:** Display timestamped events. Candidate capabilities: storage.
- **APP-07-10 — Data Archive:** Manage historical retention. Candidate capabilities: storage.
- **APP-07-11 — Schema Registry:** Version shared data contracts. Candidate capabilities: storage.
- **APP-07-12 — Data Quality:** Flag incomplete and invalid measurements. Candidate capabilities: storage.

## Intelligence

- **APP-08-01 — Pattern Explorer:** Discover recurring measured patterns. Candidate capabilities: storage.
- **APP-08-02 — Learning Studio:** Train bounded compatible classifiers. Candidate capabilities: storage.
- **APP-08-03 — Anomaly Detector:** Flag unusual observations. Candidate capabilities: storage.
- **APP-08-04 — Feature Explorer:** Extract measurable characteristics. Candidate capabilities: storage.
- **APP-08-05 — Classification Studio:** Manage classes and evidence. Candidate capabilities: storage.
- **APP-08-06 — Prediction Engine:** Evaluate candidate forecasting models. Candidate capabilities: storage.
- **APP-08-07 — Knowledge Base:** Maintain structured local knowledge. Candidate capabilities: storage.
- **APP-08-08 — Context Engine:** Combine relevant observations. Candidate capabilities: storage.
- **APP-08-09 — AI Bridge:** Use consented external AI services. Candidate capabilities: storage, external.service.
- **APP-08-10 — Model Manager:** Inspect model compatibility and versions. Candidate capabilities: storage.
- **APP-08-11 — Evaluation Lab:** Compare accuracy and failure cases. Candidate capabilities: storage.
- **APP-08-12 — Human Review:** Correct inferred labels and retain provenance. Candidate capabilities: storage.

## Navigation

- **APP-09-01 — Maps:** View compatible online or offline maps. Candidate capabilities: display, touch.
- **APP-09-02 — Route:** Record and interpret route activity. Candidate capabilities: display, touch.
- **APP-09-03 — GPS Explorer:** Inspect external GNSS readings. Candidate capabilities: display, touch, external.gnss.
- **APP-09-04 — Compass Studio:** Measure supported orientation. Candidate capabilities: display, touch.
- **APP-09-05 — Motion Explorer:** Visualize IMU data. Candidate capabilities: display, touch, imu.
- **APP-09-06 — Trip Recorder:** Record journey sessions. Candidate capabilities: display, touch.
- **APP-09-07 — Geofence Manager:** Manage consented location events. Candidate capabilities: display, touch, external.gnss.
- **APP-09-08 — Spatial Notebook:** Annotate geographic observations. Candidate capabilities: display, touch.
- **APP-09-09 — Field Survey:** Collect georeferenced measurements. Candidate capabilities: display, touch, external.gnss.
- **APP-09-10 — Navigation Dashboard:** Combine supported navigation readings. Candidate capabilities: display, touch, external.gnss.
- **APP-09-11 — Track Replay:** Review recorded journeys. Candidate capabilities: display, touch.
- **APP-09-12 — Coordinate Tools:** Convert supported coordinate formats. Candidate capabilities: display, touch.

## Fleet

- **APP-10-01 — Delivery Manager:** Organize delivery work. Candidate capabilities: storage.
- **APP-10-02 — Stop Analyzer:** Review stop evidence. Candidate capabilities: storage.
- **APP-10-03 — Shift Recorder:** Record work sessions. Candidate capabilities: storage.
- **APP-10-04 — Mileage Tracker:** Calculate verified distance records. Candidate capabilities: storage.
- **APP-10-05 — Vehicle Dashboard:** Display supported vehicle telemetry. Candidate capabilities: storage.
- **APP-10-06 — Fleet Monitor:** Observe authorized fleet data. Candidate capabilities: storage.
- **APP-10-07 — Maintenance Log:** Track service history. Candidate capabilities: storage.
- **APP-10-08 — Cargo Manager:** Organize cargo records. Candidate capabilities: storage.
- **APP-10-09 — Route Optimizer:** Compare route plans with external routing. Candidate capabilities: storage, external.service.
- **APP-10-10 — Operations Report:** Summarize operational metrics. Candidate capabilities: storage.
- **APP-10-11 — Safety Checklist:** Complete parked pre-trip checks. Candidate capabilities: storage.
- **APP-10-12 — Dispatch Notebook:** Record assignments and handoffs. Candidate capabilities: storage.

## Automation

- **APP-11-01 — Automation Studio:** Compose visual workflows. Candidate capabilities: storage.
- **APP-11-02 — Event Manager:** Route typed events. Candidate capabilities: storage.
- **APP-11-03 — Rule Engine:** Evaluate bounded conditions. Candidate capabilities: storage.
- **APP-11-04 — Task Scheduler:** Schedule authorized jobs. Candidate capabilities: storage, clock.
- **APP-11-05 — Trigger Manager:** Configure event triggers. Candidate capabilities: storage.
- **APP-11-06 — Action Manager:** Dispatch permission-checked actions. Candidate capabilities: storage.
- **APP-11-07 — Notification Center:** Deliver local notifications. Candidate capabilities: storage.
- **APP-11-08 — Workflow Monitor:** Inspect workflow outcomes. Candidate capabilities: storage.
- **APP-11-09 — Macro Studio:** Build reusable action sequences. Candidate capabilities: storage.
- **APP-11-10 — Scene Manager:** Apply named configurations. Candidate capabilities: storage.
- **APP-11-11 — Workflow Simulator:** Preview rule outcomes without actuating. Candidate capabilities: storage.
- **APP-11-12 — Approval Queue:** Review actions needing user consent. Candidate capabilities: storage.

## Home & IoT

- **APP-12-01 — Home Dashboard:** View compatible home equipment. Candidate capabilities: radio.wifi.
- **APP-12-02 — Device Catalog:** Inventory authorized equipment. Candidate capabilities: radio.wifi.
- **APP-12-03 — Lighting Control:** Control compatible lighting. Candidate capabilities: radio.wifi, external.actuator.
- **APP-12-04 — Climate Monitor:** Observe environmental conditions. Candidate capabilities: radio.wifi, external.sensor.
- **APP-12-05 — Energy Monitor:** Read supported energy measurements. Candidate capabilities: radio.wifi, external.sensor.
- **APP-12-06 — Appliance Manager:** Manage documented appliance interfaces. Candidate capabilities: radio.wifi, external.actuator.
- **APP-12-07 — MQTT Studio:** Use authorized MQTT broker topics. Candidate capabilities: radio.wifi.
- **APP-12-08 — Sensor Network:** Collect distributed sensor readings. Candidate capabilities: radio.wifi.
- **APP-12-09 — Greenhouse Monitor:** Track growing conditions. Candidate capabilities: radio.wifi, external.sensor.
- **APP-12-10 — Remote Dashboard:** View authorized remote equipment. Candidate capabilities: radio.wifi, external.service.
- **APP-12-11 — Water Monitor:** Record supported flow and leak sensor readings. Candidate capabilities: radio.wifi, external.sensor.
- **APP-12-12 — Home Scene Editor:** Organize explicit equipment actions. Candidate capabilities: radio.wifi.

## Office

- **APP-13-01 — Notes:** Create and organize notes. Candidate capabilities: display, touch, storage.
- **APP-13-02 — Writer:** Edit lightweight text documents. Candidate capabilities: display, touch, storage.
- **APP-13-03 — Sheets:** Work with bounded tabular calculations. Candidate capabilities: display, touch, storage.
- **APP-13-04 — Calendar:** Manage calendar entries. Candidate capabilities: display, touch, storage, clock.
- **APP-13-05 — Tasks:** Track tasks and reminders. Candidate capabilities: display, touch, storage.
- **APP-13-06 — Clock:** Display and set time. Candidate capabilities: display, touch, storage, clock.
- **APP-13-07 — Calculator:** Perform general calculations. Candidate capabilities: display, touch, storage.
- **APP-13-08 — Journal:** Record personal or operational entries. Candidate capabilities: display, touch, storage.
- **APP-13-09 — Projects:** Organize project work. Candidate capabilities: display, touch, storage.
- **APP-13-10 — Reader:** Read supported document formats. Candidate capabilities: display, touch, storage.
- **APP-13-11 — Contact Notebook:** Maintain local consented contact records. Candidate capabilities: display, touch, storage.
- **APP-13-12 — Meeting Notebook:** Capture agendas and decisions. Candidate capabilities: display, touch, storage.

## Files

- **APP-14-01 — File Explorer:** Browse permitted storage. Candidate capabilities: storage.
- **APP-14-02 — Storage Manager:** View space and mount status. Candidate capabilities: storage.
- **APP-14-03 — File Search:** Find accessible files. Candidate capabilities: storage.
- **APP-14-04 — File Inspector:** Inspect metadata and supported formats. Candidate capabilities: storage.
- **APP-14-05 — Archive Manager:** Read supported archives safely. Candidate capabilities: storage.
- **APP-14-06 — File Transfer:** Transfer selected files. Candidate capabilities: storage.
- **APP-14-07 — Backup Studio:** Create verified backups. Candidate capabilities: storage.
- **APP-14-08 — Synchronizer:** Compare and reconcile selected data. Candidate capabilities: storage.
- **APP-14-09 — File Organizer:** Categorize files and collections. Candidate capabilities: storage.
- **APP-14-10 — Integrity Checker:** Verify hashes and consistency. Candidate capabilities: storage.
- **APP-14-11 — Trash & Restore:** Recover explicitly removed files. Candidate capabilities: storage.
- **APP-14-12 — Storage Health:** Report mount and I/O failures. Candidate capabilities: storage.

## Media

- **APP-15-01 — Audio Recorder:** Record consented local audio. Candidate capabilities: display, touch, audio.
- **APP-15-02 — Audio Player:** Play supported audio formats. Candidate capabilities: display, touch, audio.
- **APP-15-03 — Audio Laboratory:** Analyze microphone or imported samples. Candidate capabilities: display, touch, audio.
- **APP-15-04 — Camera Studio:** Capture with supported camera. Candidate capabilities: display, touch, camera.
- **APP-15-05 — Image Viewer:** Browse compatible images. Candidate capabilities: display, touch.
- **APP-15-06 — Video Viewer:** Play supported video formats. Candidate capabilities: display, touch.
- **APP-15-07 — Media Catalog:** Organize local media. Candidate capabilities: display, touch.
- **APP-15-08 — Voice Notes:** Attach audio to notes. Candidate capabilities: display, touch, audio.
- **APP-15-09 — Sound Generator:** Generate audible test tones. Candidate capabilities: display, touch, audio.
- **APP-15-10 — Media Dashboard:** Coordinate media controls. Candidate capabilities: display, touch.
- **APP-15-11 — Photo Annotator:** Label local images. Candidate capabilities: display, touch.
- **APP-15-12 — Audio Meter:** Display calibrated or relative audio levels. Candidate capabilities: display, touch, audio.

## Creative

- **APP-16-01 — Sketchbook:** Draw with touch input. Candidate capabilities: display, touch.
- **APP-16-02 — Diagram Studio:** Create technical diagrams. Candidate capabilities: display, touch.
- **APP-16-03 — Mind Map:** Organize linked ideas. Candidate capabilities: display, touch.
- **APP-16-04 — Canvas:** Arrange visual objects. Candidate capabilities: display, touch.
- **APP-16-05 — Pixel Studio:** Draw icons and pixel art. Candidate capabilities: display, touch.
- **APP-16-06 — Color Laboratory:** Explore color values. Candidate capabilities: display, touch.
- **APP-16-07 — Layout Designer:** Prototype interface layouts. Candidate capabilities: display, touch.
- **APP-16-08 — Dashboard Designer:** Configure information panels. Candidate capabilities: display, touch.
- **APP-16-09 — Animation Studio:** Create simple frame animations. Candidate capabilities: display, touch.
- **APP-16-10 — Presentation Viewer:** View supported slides. Candidate capabilities: display, touch.
- **APP-16-11 — Storyboard:** Arrange scene descriptions. Candidate capabilities: display, touch.
- **APP-16-12 — Icon Library:** Manage reusable visual assets. Candidate capabilities: display, touch.

## Developer

- **APP-17-01 — Code Editor:** Edit source text. Candidate capabilities: storage.
- **APP-17-02 — Script Runner:** Run bounded approved scripts. Candidate capabilities: storage.
- **APP-17-03 — Serial Terminal:** Communicate with local serial devices. Candidate capabilities: storage, uart.
- **APP-17-04 — Debug Console:** Review diagnostic events. Candidate capabilities: storage.
- **APP-17-05 — API Explorer:** Use authorized APIs. Candidate capabilities: storage, external.service.
- **APP-17-06 — GitHub Bridge:** Work with consented repository access. Candidate capabilities: storage, external.service.
- **APP-17-07 — Build Manager:** Coordinate external builds. Candidate capabilities: storage.
- **APP-17-08 — Firmware Manager:** Verify and install compatible images. Candidate capabilities: storage.
- **APP-17-09 — Module Designer:** Scaffold apps. Candidate capabilities: storage.
- **APP-17-10 — Test Laboratory:** Run supported test suites. Candidate capabilities: storage.
- **APP-17-11 — Manifest Inspector:** Validate app compatibility declarations. Candidate capabilities: storage.
- **APP-17-12 — Release Notebook:** Record build and release evidence. Candidate capabilities: storage.

## Security

- **APP-18-01 — Security Dashboard:** Summarize configuration status. Candidate capabilities: storage.
- **APP-18-02 — Network Health:** Diagnose authorized network health. Candidate capabilities: storage.
- **APP-18-03 — Certificate Manager:** Inspect certificates and trust expiry. Candidate capabilities: storage.
- **APP-18-04 — Credential Vault:** Store secrets using supported protections. Candidate capabilities: storage, secure.storage.
- **APP-18-05 — Access Manager:** Review capability grants. Candidate capabilities: storage.
- **APP-18-06 — Audit Log:** Review system security events. Candidate capabilities: storage.
- **APP-18-07 — Integrity Monitor:** Check software and data hashes. Candidate capabilities: storage.
- **APP-18-08 — Privacy Manager:** Control collection and retention. Candidate capabilities: storage.
- **APP-18-09 — Security Diagnostics:** Evaluate defensive configuration. Candidate capabilities: storage.
- **APP-18-10 — Incident Notebook:** Document security observations. Candidate capabilities: storage.
- **APP-18-11 — Trust Store:** Review approved publisher keys. Candidate capabilities: storage.
- **APP-18-12 — Package Quarantine:** Hold untrusted packages for review. Candidate capabilities: storage.

## Utilities

- **APP-19-01 — Unit Converter:** Convert supported units. Candidate capabilities: display, touch.
- **APP-19-02 — Stopwatch:** Measure elapsed time. Candidate capabilities: display, touch, clock.
- **APP-19-03 — Countdown:** Set local timers. Candidate capabilities: display, touch, clock.
- **APP-19-04 — QR Studio:** Create and read supported QR codes. Candidate capabilities: display, touch.
- **APP-19-05 — Barcode Manager:** Process supported barcodes. Candidate capabilities: display, touch.
- **APP-19-06 — Reference Library:** Browse offline references. Candidate capabilities: display, touch.
- **APP-19-07 — Weather Station:** Display sensor or sourced weather readings. Candidate capabilities: display, touch, external.sensor.
- **APP-19-08 — System Monitor:** Show resource usage. Candidate capabilities: display, touch.
- **APP-19-09 — Accessibility Tools:** Adjust readable and usable interactions. Candidate capabilities: display, touch.
- **APP-19-10 — Emergency Reference:** View offline reference material. Candidate capabilities: display, touch.
- **APP-19-11 — Randomizer:** Generate non-security random selections. Candidate capabilities: display, touch.
- **APP-19-12 — Checklist Builder:** Create reusable checklists. Candidate capabilities: display, touch.

## Experimental

- **APP-20-01 — Software Defined Radio Lab:** Research recoverable raw RF acquisition. Candidate capabilities: display, touch, external.rf.
- **APP-20-02 — Signal Learning Lab:** Evaluate measured signal classifiers. Candidate capabilities: display, touch.
- **APP-20-03 — Sensor Fusion Lab:** Combine calibrated sensor sources. Candidate capabilities: display, touch, imu.
- **APP-20-04 — Edge Computing Lab:** Evaluate distributed workloads. Candidate capabilities: display, touch.
- **APP-20-05 — Digital Twin Studio:** Model measured physical systems. Candidate capabilities: display, touch.
- **APP-20-06 — Robotics Lab:** Experiment with compatible robotics. Candidate capabilities: display, touch, external.actuator.
- **APP-20-07 — Machine Vision Lab:** Evaluate bounded image analysis. Candidate capabilities: display, touch, camera.
- **APP-20-08 — Spatial Intelligence Lab:** Explore spatial data models. Candidate capabilities: display, touch.
- **APP-20-09 — Adaptive Interface Lab:** Evaluate adaptive UI concepts. Candidate capabilities: display, touch.
- **APP-20-10 — Hardware Sandbox:** Test isolated hardware interfaces. Candidate capabilities: display, touch.
- **APP-20-11 — Timing Research Lab:** Measure clock drift and latency. Candidate capabilities: display, touch.
- **APP-20-12 — Benchmark Lab:** Compare reproducible resource workloads. Candidate capabilities: display, touch.

## Education

- **APP-21-01 — Learning Cards:** Review spaced-repetition cards. Candidate capabilities: display, touch.
- **APP-21-02 — Quiz Studio:** Create and take local quizzes. Candidate capabilities: display, touch.
- **APP-21-03 — Math Tutor:** Practice arithmetic and algebra. Candidate capabilities: display, touch.
- **APP-21-04 — Geometry Lab:** Explore geometric constructions. Candidate capabilities: display, touch.
- **APP-21-05 — Physics Notebook:** Record classroom experiments. Candidate capabilities: display, touch.
- **APP-21-06 — Chemistry Reference:** Browse reference data. Candidate capabilities: display, touch.
- **APP-21-07 — Language Practice:** Practice vocabulary and phrases. Candidate capabilities: display, touch.
- **APP-21-08 — Lesson Planner:** Organize learning activities. Candidate capabilities: display, touch.
- **APP-21-09 — Electronics Trainer:** Learn basic circuit concepts. Candidate capabilities: display, touch.
- **APP-21-10 — Programming Primer:** Practice small coding exercises. Candidate capabilities: display, touch.
- **APP-21-11 — Science Fair Planner:** Plan and document projects. Candidate capabilities: display, touch.
- **APP-21-12 — Learning Progress:** Review study outcomes. Candidate capabilities: display, touch.

## Field Science

- **APP-22-01 — Field Journal:** Record structured field observations. Candidate capabilities: storage.
- **APP-22-02 — Species Notebook:** Annotate observations without automatic identification claims. Candidate capabilities: storage.
- **APP-22-03 — Weather Log:** Record weather observations. Candidate capabilities: storage.
- **APP-22-04 — Soil Lab:** Read supported soil sensors. Candidate capabilities: storage, external.sensor.
- **APP-22-05 — Water Quality Log:** Record supported water measurements. Candidate capabilities: storage, external.sensor.
- **APP-22-06 — Light Meter:** Measure supported light readings. Candidate capabilities: storage, external.sensor.
- **APP-22-07 — Air Quality Log:** Observe compatible air sensors. Candidate capabilities: storage, external.sensor.
- **APP-22-08 — Site Survey:** Record site conditions and evidence. Candidate capabilities: storage.
- **APP-22-09 — Sampling Planner:** Plan repeatable sampling. Candidate capabilities: storage.
- **APP-22-10 — Observation Atlas:** Organize field records by site. Candidate capabilities: storage.
- **APP-22-11 — Equipment Checklist:** Prepare field instruments. Candidate capabilities: storage.
- **APP-22-12 — Field Report:** Summarize documented measurements. Candidate capabilities: storage.

## Workshop

- **APP-23-01 — Tool Inventory:** Track tools and location labels. Candidate capabilities: display, touch, storage.
- **APP-23-02 — Job Card:** Record workshop jobs. Candidate capabilities: display, touch, storage.
- **APP-23-03 — Cut List:** Calculate material cut requirements. Candidate capabilities: display, touch, storage.
- **APP-23-04 — Measurement Notebook:** Record dimensional measurements. Candidate capabilities: display, touch, storage.
- **APP-23-05 — Fastener Reference:** Browse fastener data. Candidate capabilities: display, touch, storage.
- **APP-23-06 — Torque Reference:** Record manufacturer-sourced torque values. Candidate capabilities: display, touch, storage.
- **APP-23-07 — Maintenance Planner:** Schedule equipment maintenance. Candidate capabilities: display, touch, storage.
- **APP-23-08 — Stock Tracker:** Track workshop consumables. Candidate capabilities: display, touch, storage.
- **APP-23-09 — 3D Print Monitor:** View authorized printer status. Candidate capabilities: display, touch, storage.
- **APP-23-10 — CNC Job Viewer:** Review job files without machine actuation. Candidate capabilities: display, touch, storage.
- **APP-23-11 — Assembly Checklist:** Track assembly steps. Candidate capabilities: display, touch, storage.
- **APP-23-12 — Workshop Report:** Summarize work and materials. Candidate capabilities: display, touch, storage.

## Business

- **APP-24-01 — Inventory Ledger:** Track stock movements. Candidate capabilities: storage.
- **APP-24-02 — Purchase Log:** Record purchases. Candidate capabilities: storage.
- **APP-24-03 — Expense Notebook:** Record business expenses. Candidate capabilities: storage.
- **APP-24-04 — Invoice Drafts:** Create local invoice drafts. Candidate capabilities: storage.
- **APP-24-05 — Sales Register:** Record manual sales entries. Candidate capabilities: storage.
- **APP-24-06 — Customer Notes:** Maintain consented customer records. Candidate capabilities: storage.
- **APP-24-07 — Time Billing:** Track billable sessions. Candidate capabilities: storage.
- **APP-24-08 — Estimate Builder:** Prepare job estimates. Candidate capabilities: storage.
- **APP-24-09 — Asset Register:** Inventory business assets. Candidate capabilities: storage.
- **APP-24-10 — Budget Planner:** Compare planned and actual expenses. Candidate capabilities: storage.
- **APP-24-11 — Work Order Board:** Organize operational jobs. Candidate capabilities: storage.
- **APP-24-12 — Business Dashboard:** Summarize local records. Candidate capabilities: storage.

## Personal

- **APP-25-01 — Habit Tracker:** Record daily habits. Candidate capabilities: storage.
- **APP-25-02 — Reading Log:** Track books and notes. Candidate capabilities: storage.
- **APP-25-03 — Shopping List:** Organize shopping items. Candidate capabilities: storage.
- **APP-25-04 — Meal Planner:** Plan meals and ingredients. Candidate capabilities: storage.
- **APP-25-05 — Recipe Notebook:** Store recipes. Candidate capabilities: storage.
- **APP-25-06 — Home Inventory:** Record household assets. Candidate capabilities: storage.
- **APP-25-07 — Garden Journal:** Track gardening observations. Candidate capabilities: storage.
- **APP-25-08 — Travel Checklist:** Prepare for trips. Candidate capabilities: storage.
- **APP-25-09 — Personal Budget:** Track manual spending categories. Candidate capabilities: storage.
- **APP-25-10 — Goal Planner:** Review personal goals. Candidate capabilities: storage.
- **APP-25-11 — Reminder Board:** Display local reminders. Candidate capabilities: storage.
- **APP-25-12 — Routine Designer:** Create repeatable routines. Candidate capabilities: storage.

## Accessibility

- **APP-26-01 — Large Text Mode:** Provide enlarged readable text. Candidate capabilities: display, touch.
- **APP-26-02 — Contrast Profiles:** Configure contrast preferences. Candidate capabilities: display, touch.
- **APP-26-03 — Touch Targets:** Configure accessible control sizing. Candidate capabilities: display, touch.
- **APP-26-04 — Input Remapper:** Remap supported local input. Candidate capabilities: display, touch.
- **APP-26-05 — Switch Access:** Support compatible external switches. Candidate capabilities: display, touch.
- **APP-26-06 — Visual Alerts:** Show non-audio alert indicators. Candidate capabilities: display, touch.
- **APP-26-07 — Reading Aid:** Offer readable text layout. Candidate capabilities: display, touch.
- **APP-26-08 — Focus Mode:** Reduce visual distractions. Candidate capabilities: display, touch.
- **APP-26-09 — Gesture Trainer:** Teach supported touch gestures. Candidate capabilities: display, touch.
- **APP-26-10 — Accessibility Audit:** Review app UI requirements. Candidate capabilities: display, touch.
- **APP-26-11 — Language Profiles:** Manage localization preferences. Candidate capabilities: display, touch.
- **APP-26-12 — Assistive Dashboard:** Collect accessible controls. Candidate capabilities: display, touch.

## Collaboration

- **APP-27-01 — Shared Notebook:** Exchange consented note files. Candidate capabilities: storage, radio.wifi.
- **APP-27-02 — Project Board:** Coordinate project tasks. Candidate capabilities: storage, radio.wifi.
- **APP-27-03 — Handoff Log:** Record team handoffs. Candidate capabilities: storage, radio.wifi.
- **APP-27-04 — Comment Viewer:** Review shared annotations. Candidate capabilities: storage, radio.wifi.
- **APP-27-05 — File Exchange:** Share selected files with permission. Candidate capabilities: storage, radio.wifi.
- **APP-27-06 — Session Review:** Share curated experiment summaries. Candidate capabilities: storage, radio.wifi.
- **APP-27-07 — Feedback Desk:** Record app feedback. Candidate capabilities: storage, radio.wifi.
- **APP-27-08 — Issue Tracker:** Review authorized project issues. Candidate capabilities: storage, radio.wifi.
- **APP-27-09 — Contributor Profile:** Manage opt-in contributor identity. Candidate capabilities: storage, radio.wifi.
- **APP-27-10 — Peer Review:** Review submissions and evidence. Candidate capabilities: storage, radio.wifi.
- **APP-27-11 — Team Checklist:** Coordinate shared checklists. Candidate capabilities: storage, radio.wifi.
- **APP-27-12 — Collaboration Archive:** Preserve selected shared records. Candidate capabilities: storage, radio.wifi.

## Community

- **APP-28-01 — App Catalog:** Browse available and planned applications. Candidate capabilities: radio.wifi, storage.
- **APP-28-02 — Package Browser:** Inspect app package metadata. Candidate capabilities: radio.wifi, storage.
- **APP-28-03 — Download Queue:** Manage verified selected downloads. Candidate capabilities: radio.wifi, storage.
- **APP-28-04 — Publisher Console:** Prepare publisher submissions. Candidate capabilities: radio.wifi, storage.
- **APP-28-05 — Submission Wizard:** Validate candidate app metadata. Candidate capabilities: radio.wifi, storage.
- **APP-28-06 — Review Desk:** Review package quality and trust evidence. Candidate capabilities: radio.wifi, storage.
- **APP-28-07 — Release Channel Manager:** Select stable or preview channels. Candidate capabilities: radio.wifi, storage.
- **APP-28-08 — Compatibility Finder:** Match app needs against hardware. Candidate capabilities: radio.wifi, storage.
- **APP-28-09 — App Collections:** Create curated app lists. Candidate capabilities: radio.wifi, storage.
- **APP-28-10 — Community Feedback:** Submit consented reports. Candidate capabilities: radio.wifi, storage.
- **APP-28-11 — Catalog Sync:** Refresh a verified catalog index. Candidate capabilities: radio.wifi, storage, external.service.
- **APP-28-12 — License Explorer:** Inspect distribution license declarations. Candidate capabilities: radio.wifi, storage.

## Diagnostics

- **APP-29-01 — Boot Inspector:** Review startup checkpoints. Candidate capabilities: display, touch, storage.
- **APP-29-02 — Crash Notebook:** Record fault evidence. Candidate capabilities: display, touch, storage.
- **APP-29-03 — Memory Inspector:** Report heap and PSRAM metrics. Candidate capabilities: display, touch, storage.
- **APP-29-04 — Storage Probe:** Test permitted temporary storage. Candidate capabilities: display, touch, storage.
- **APP-29-05 — Radio Health:** Review hosted radio initialization outcomes. Candidate capabilities: display, touch, storage.
- **APP-29-06 — Battery Test:** Observe discharge and charging data. Candidate capabilities: display, touch, storage.
- **APP-29-07 — Touch Test:** Inspect touch points and edges. Candidate capabilities: display, touch, storage.
- **APP-29-08 — Display Probe:** Draw colors text and touch markers. Candidate capabilities: display, touch, storage.
- **APP-29-09 — Integration Runner:** Execute documented integration checks. Candidate capabilities: display, touch, storage.
- **APP-29-10 — Recovery Drill:** Verify backup and restore readiness. Candidate capabilities: display, touch, storage.
- **APP-29-11 — Fault Injection Lab:** Simulate recoverable test faults. Candidate capabilities: display, touch, storage.
- **APP-29-12 — Acceptance Tracker:** Record hardware validation evidence. Candidate capabilities: display, touch, storage.

## Games & Leisure

- **APP-30-01 — Dice Roller:** Roll virtual dice. Candidate capabilities: display, touch.
- **APP-30-02 — Counter Game:** Count scores locally. Candidate capabilities: display, touch.
- **APP-30-03 — Puzzle Board:** Play simple tile puzzles. Candidate capabilities: display, touch.
- **APP-30-04 — Memory Match:** Match pairs. Candidate capabilities: display, touch.
- **APP-30-05 — Word Practice:** Play local word challenges. Candidate capabilities: display, touch.
- **APP-30-06 — Drawing Game:** Draw prompts with touch. Candidate capabilities: display, touch.
- **APP-30-07 — Chess Board:** Maintain a local chess board. Candidate capabilities: display, touch.
- **APP-30-08 — Card Scorekeeper:** Track card-game scores. Candidate capabilities: display, touch.
- **APP-30-09 — Reaction Timer:** Measure response time for recreation. Candidate capabilities: display, touch.
- **APP-30-10 — Game Collection:** Browse local games. Candidate capabilities: display, touch.
- **APP-30-11 — Sound Toy:** Play original tones. Candidate capabilities: display, touch, audio.
- **APP-30-12 — Daily Challenge:** Present offline challenges. Candidate capabilities: display, touch.
- **APP-30-13 — Arcade:** Trusted compiled game and advanced application module shell. Candidate capabilities: display, touch.
- **APP-30-14 — Card collection catalog:** Offline strategic card catalogue and original card workshop. Candidate capabilities: display, touch, storage.
- **APP-30-15 — Paddle game:** Offline touch-controlled paddle game against CPU. Candidate capabilities: display, touch.
- **APP-30-16 — Audio sampler and arranger:** 32-pad sampler, sequencer/live looper, groups, patterns/songs, WAV/MP3 player and precision editor. Candidate capabilities: display, touch, storage, audio, usb.

