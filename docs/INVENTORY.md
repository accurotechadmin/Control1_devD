# Cross-domain engineering responsibilities

This catalog is a menu of potential engineering responsibilities for original Tab5 projects. Stable IDs distinguish viewpoints; they do not impose an architecture or imply a feature exists. The [catalog directory](../inventory/README.md) maps related records.

## Foundational meaning and identity

- **N-01-01 — Thing identity:** Identity is a stable subject reference, not its display title, path, content hash or permission.
- **N-01-02 — Revision identity:** A revision records a state of an identified subject; distinct object identity does not follow merely from change.
- **N-01-03 — Model definition:** Defines reusable meaning and allowable shape; separate from installed component and deployment.
- **N-01-04 — System definition:** Declares a composition of definitions and relationships; not evidence of execution.
- **N-01-05 — Template and derivation:** Reusable source for a replication or adaptation operation; provenance and derivation semantics remain open.
- **N-01-06 — Information properties:** Meaning and state belong to a subject under an explicit definition; storage and view are realization concerns.
- **N-01-07 — Lineage and relationship:** Typed, directed relationship with separately identified endpoints, meaning and provenance.
- **N-01-08 — Schema validation:** Valid syntax or schema conformance does not establish accepted policy or runtime behavior.

## Composition and configuration

- **N-02-01 — Workspace membership:** Composition is scoped to a workspace; a member can reference an existing Thing or create an Object with lineage.
- **N-02-02 — Object materialization:** An independent Object has its own ID and properties with Parent Thing metadata.
- **N-02-03 — Sets and collections:** Organize identified items and associated context, independent of storage ownership and original identities.
- **N-02-04 — Definition resolution:** Choose compatible model definitions, components and versions for concrete configuration.
- **N-02-05 — Live edit proposal:** Preview changes to eligible configuration and components, resolve impact, authorize and apply or stage.
- **N-02-06 — Profile selection:** Select versioned profile settings for the context; retain inactive and active state separately.
- **N-02-07 — Optional composition:** Apps and services may connect without creating implicit mandatory dependencies.

## Operations and lifecycle

- **N-03-01 — Request and intent:** An incoming command or query identifies actor, target, arguments and requested effect.
- **N-03-02 — Admission and scheduling:** Admit accepted work with resource conditions and bounded execution.
- **N-03-03 — Task and session lifecycle:** Track task/session lifetimes separately from UI focus and navigation.
- **N-03-04 — Partial and unknown outcome:** An operation may be denied, fail, partially complete or have unknown final state.
- **N-03-05 — Event and notification:** Record occurrence, state transitions and notifications without conflating them with commands.
- **N-03-06 — Retry and cancellation:** Retry requires defined idempotency or explicit approval; cancellation distinguishes requested from actual stop.
- **N-03-07 — App admission and loader:** Manage install and runtime lifecycle under declared compatibility, capability and package authority.

## Authority, security and privacy

- **N-04-01 — Access decision:** Permissions are actor, action, target and context-specific; separate disclosure and operation.
- **N-04-02 — Credential custody:** Secrets such as keys and Wi-Fi profiles belong to protected stores, not global app state or logs.
- **N-04-03 — Trust and provenance:** Authenticity and integrity are different; source/release hashes alone do not prove trust.
- **N-04-04 — Untrusted content:** Imported documents, web content, media and packages are data and must be bounded and validated.
- **N-04-05 — Isolation:** Modular source and shared process do not establish execution isolation.
- **N-04-06 — Consent and disclosure:** Consent is scoped and tied to exact action/effect; no inferred grant through UI selection.
- **N-04-07 — Privacy and retention:** Separate server, device, app and workspace custody; decide what may be retained and exported.

## Boot, recovery and updates

- **N-05-01 — Minimal protected startup:** Boot essential functions independent of optional app, removable storage and network.
- **N-05-02 — Target profile gate:** Match validated board, attachment and firmware compatibility before activating device-specific paths.
- **N-05-03 — Intake scan:** Optional package/firmware intake from explicitly selected media; incompatible or untrusted content must not silently run.
- **N-05-04 — Update manifest:** Identify artifact, type, revision, size, integrity and compatibility.
- **N-05-05 — Boot selection and rollback:** Choose authorized boot candidate and safe recovery without losing durable settings.
- **N-05-06 — Recovery interaction:** Provide protected diagnostics and safe recovery commands, not unrestricted mutation.
- **N-05-07 — Package removal:** Removal, uninstall, rollback and data retention are distinct operations.

## Board identity, compute and electrical

- **N-06-01 — Assembly and panel identity:** Board family names and display controller variant signals are insufficient for exact assembly identification.
- **N-06-02 — CPU and memory:** Separate CPU cores, low-power core, internal working RAM, external PSRAM, flash and partition budgets.
- **N-06-03 — Bus topology:** Maintain board-level mapping of GPIO, I2C, SDIO, display/camera lanes and expansion.
- **N-06-04 — Power domains:** Battery, charger, rails, regulators, reset and sleep behavior are separate from UI estimates.
- **N-06-05 — Connector and electrical expansion:** Ports, pins, power/logic levels and external connector compatibility; board-specific.
- **N-06-06 — Mechanical/optional hardware:** Enclosure, mounts, external keyboard, battery and other options are inventory subjects not all software-addressable.

## Storage, persistence and data custody

- **N-07-01 — Volume identity:** Stable volume identity plus generation, presence/readiness, mode and mount state.
- **N-07-02 — Internal flash and settings:** Partition layout, persistent settings and firmware images must not be conflated with general files.
- **N-07-03 — Removable SD media:** Card custody, compatible filesystem, mounting and unmounting independent of file UI.
- **N-07-04 — External USB storage:** Detect external media via supported transport and provide scoped volume access.
- **N-07-05 — Scoped file operations:** Browse, create, read, copy, move, rename and delete with explicit roots, conflicts and outputs.
- **N-07-06 — Staging and journal:** Write to staged location, verify bytes, publish and report committed state; preserve source until success.
- **N-07-07 — Trash, restore and undo:** Deletion to trash is distinct from permanent deletion, session undo or restoration.
- **N-07-08 — Backup, retention and restore:** Versioned backup is distinct from live sync and from an image of volatile state.
- **N-07-09 — Attachment and object custody:** Store referenced immutable artifacts separately from labels or presentation and relation membership.
- **N-07-10 — Sync and conflict resolution:** Reconcile revisions across endpoints with explicit conflict rights, offline queue and receipt.

## Interaction, accessibility and presentation

- **N-08-01 — Shell, desktop and launcher:** User navigates apps/workspaces and resumes tasks without owning every domain operation.
- **N-08-02 — Navigation and focus:** Track logical location, input target, selection and history with valid fallback.
- **N-08-03 — Input mapping:** Translate touch/pointer/key/gesture to semantic operations in a specific context.
- **N-08-04 — Keyboard and text entry:** Layouts, composition, modifiers, secret input and alternate keyboard controls.
- **N-08-05 — Presentation and visualization:** Views may display list, grid, tree, canvas, timeline, map or chart based on available data.
- **N-08-06 — Profile manager:** Select, validate, preview, activate and revert safe profiles under protected role.
- **N-08-07 — Accessibility:** User outcome must remain operable with appropriate alternate input, focus, readable text and feedback.
- **N-08-08 — Themes, layout and orientation:** Adapt colors, backgrounds, text sizing, viewport and orientation under preferences and hardware constraints.
- **N-08-09 — Context and command actions:** Expose eligible operations in contextual controls without making them authority decisions.
- **N-08-10 — System feedback and status:** Show availability, degraded states, errors, pending work and progress with user-understandable reason.

## Hardware providers and resource management

- **N-09-01 — Capability description:** Declare supported capability independently of detected, ready, authorized and currently available.
- **N-09-02 — Resource leases:** Single owner or declared sharing; acquire, release and cancel with admission checks.
- **N-09-03 — Hardware provider contract:** Use typed API to read/operate display, touch, sensors, power, audio, radio and storage.
- **N-09-04 — Availability and fault status:** Distinguish unknown, absent, denied, busy, unsupported and failed rather than presenting false values.
- **N-09-05 — Board adapter:** Isolate board-specific driver and pin details below portable capabilities.
- **N-09-06 — Diagnostics via same provider:** Diagnostics use bounded operations and same resource ownership rules as real consumers.
- **N-09-07 — Runtime budgets:** Track memory, storage, buffers, CPU and bandwidth budgets per environment and concurrent task.

## Connectivity and device exchange

- **N-10-01 — Hosted radio:** P4-facing companion radio transport and its firmware/profile capabilities are separate from app-level networking.
- **N-10-02 — Wi-Fi networking:** Scan/join, profile, IP, clock, TLS, reachability and session state are distinct.
- **N-10-03 — BLE HID peer:** Pair authorized keyboard/mouse and parse reported standard events; disconnect releases state.
- **N-10-04 — USB roles:** Host/device modes, media, serial and power roles are constrained by hardware/transport.
- **N-10-05 — Serial and host file exchange:** Bounded transport carries data and receipts, separate from content interpretation and updates.
- **N-10-06 — Port and pairing:** Device-to-peer bridge uses separate identity and session trust; never infer broad authorization from pairing.
- **N-10-07 — Remote browser interaction:** Delegated browser rendering may expose sensitive content to peer.
- **N-10-08 — Expansion protocols:** External UART/RS485/Grove and other bus candidates require exact transceiver and profile.

## Measurement, time and interpretation

- **N-11-01 — Observation identity:** Record source, capture time, state, provenance, units and quality.
- **N-11-02 — IMU acquisition:** Accelerometer and gyroscope readings, sampling profile and calibration separated from interpreted motion.
- **N-11-03 — RTC and monotonic time:** Clock identity, time quality, wall clock and elapsed duration differ.
- **N-11-04 — Battery and power telemetry:** Voltage/current, estimation/learning and battery condition are distinct; visible estimate not physical certainty.
- **N-11-05 — Signal processing:** Transform raw observations into useful derived signals under explicit algorithm and provenance.
- **N-11-06 — Activity interpretation:** Label events and produce vocabulary/history from signals or records without silently changing source.
- **N-11-07 — Acquisition continuity:** Record request/start/stop/outcome and durable receipt; input release not durable proof.

## Media, capture and playback

- **N-12-01 — Audio input:** Explicit capture, sample format, bounded buffers and correct cancellation.
- **N-12-02 — Audio output:** Decoder and speaker share resource and stream state; output success needs real observation.
- **N-12-03 — Camera capture and preview:** Separate preview, capture, acceptance and attached artifact; camera identity and power domains verified.
- **N-12-04 — Media formats:** Format/codec availability, metadata, thumbnail and rendering capabilities separate from ownership and rights.
- **N-12-05 — Media playback:** Play authorized media from scoped storage with queue, seek/pause and released buffers.
- **N-12-06 — Media arrangement:** Edit project/song arrangements separate from render/playback and audio provider.
- **N-12-07 — Image annotation:** Attach capture or selected image with identity, regions, annotations and provenance.

## Applications and user outcomes

- **N-13-01 — Independent app contract:** Domain application owns purpose, accepted inputs, behavior and outputs.
- **N-13-02 — Text and annotation workspace:** Note and annotation experience, anchor identity and selected text or object context.
- **N-13-03 — Cross-device workspace:** Present ecosystems and their things and relationship context across compatible surfaces.
- **N-13-04 — Document stewardship:** Document stewardship and logging intake, update/retirement and evergreen review.
- **N-13-05 — Files:** Expose authorized operations across volumes with selection and conflict handling.
- **N-13-06 — Sensor and activity peer apps:** Independently useful processing and interpretation products with optional exchange.
- **N-13-07 — Core experience families:** Select independently useful core experiences and protected recovery or interaction controls if needed; logical experiences need not be separate executables.
- **N-13-08 — Arcade and specialized products:** History contains game/media and domain-specific experiments; keep distinct from essential OS functions.
- **N-13-09 — App catalogue and discovery:** Identify app purpose, stage, runtime, capabilities and source.

## External computing surfaces

- **N-14-01 — Windows host surface:** Desktop workspace and device-manager candidates with OS-native adapters, permissions and local recovery.
- **N-14-02 — Android mobile surface:** Mobile workspace and optional phone companion, browser relay, or native Bluetooth paths; choose appropriate boundaries.
- **N-14-03 — Web / browser extension:** Responsive web and optional popup/side drawer; page and origin boundaries.
- **N-14-04 — Support profile:** Define screen/viewport, input, OS/browser, network, accessibility and required outcomes.
- **N-14-05 — Adaptive realization:** Preserve identity, authorization and essential meaning across adaptable presentation and providers.

## Remote services and deployment

- **N-15-01 — Home server service boundaries:** Separate web management, device API, file provider, package staging, renderer, job service and messaging.
- **N-15-02 — Enrollment and identity:** Human, device, app and Thing identities must not be merged; server identity and credential lifecycle explicit.
- **N-15-03 — Worker jobs:** Job execution with resource policy, bounded queue, idempotency, expiry/cancellation and receipts.
- **N-15-04 — Remote custody:** Server data provider ownership distinct from internal, SD and PC shares.
- **N-15-05 — Community publication:** Public catalog, approved releases, submission review/moderation and revocation are separate stages.
- **N-15-06 — Remote rendering gateway:** Local vs hybrid vs delegated renderer; origin and trust boundaries.

## Engineering, build and delivery

- **N-16-01 — Source control:** Pinned source revision, clean checkout, branch and artifact provenance.
- **N-16-02 — Toolchain selection:** ESP-IDF, Arduino and PlatformIO paths differ; record dependencies and versions.
- **N-16-03 — CI and host checks:** Host tests, generated assets, build workflow and result receipts.
- **N-16-04 — Flash image packaging:** Package validated actual component/layout bytes, hashes and target compatibility.
- **N-16-05 — Artifact provenance:** A release artifact has exact type, source, size, hash, build scope and license.
- **N-16-06 — Build server and bridge:** Use an authenticated build host or CI runner with inspectable, narrowly scoped commands, clean source, version pins and artifact verification.
- **N-16-07 — Host asset generation:** Host-side rendering and packaging scripts can prepare static assets for constrained runtime.

## Diagnostics, verification and evidence

- **N-17-01 — Hardware atom diagnostics:** Each physical component, signal and observable must have a method, limits and prerequisite.
- **N-17-02 — Host simulation:** Fakes test logic and failure cases without claiming physical behavior.
- **N-17-03 — Native build evidence:** Successful compile/package checks validate a precise artifact under a precise environment.
- **N-17-04 — Owner report:** Physical observations reported by owner are important evidence with specific hardware/image/time.
- **N-17-05 — Finite semantic proof:** Abstract state checks cover specified variables, invariants and assumptions.
- **N-17-06 — Failure injection:** Verify missing, busy, denied, malfunction, cancellation and interrupted storage/update.
- **N-17-07 — Evidence status and trace:** Label evidence type, origin, time, commit, method, and unknowns.

## Governance, catalog and stewardship

- **N-18-01 — Concern registry:** Assign exclusive responsibility for each semantic property or behavior; cross-owner handoffs explicit.
- **N-18-02 — Authority and lifecycle:** Document register records authority, lifecycle, freshness and responsible roles.
- **N-18-03 — Decision and invariant:** Decisions, accepted invariants, proposals and unresolved issues separate.
- **N-18-04 — Claim ledger:** Claims qualified by evidence, authority, time and source anchor.
- **N-18-05 — Reference atlas:** General-purpose graph of concepts with editorial groupings and semantic edge qualifications.
- **N-18-06 — Release and contributor stewardship:** Control public/private projections, reviews, moderation, revocation and evidence.
- **N-18-07 — Inventory disposition:** Review adopt, adapt, reference, defer and archive decisions with reason and trace.

## Ecosystems, products and future portability

- **N-19-01 — Organization and product hierarchy:** Parent organization distinct from products and reusable system definition.
- **N-19-02 — Reusable templates:** Reusable conceptual template replication and realization approach.
- **N-19-03 — Modular operating environments:** Shared operating environments and optional app ecosystem; each product independently meaningful.
- **N-19-04 — Portable models and realizations:** A Tab5 realization may inform a reusable model and other hardware bindings; verify conformance independently.
- **N-19-05 — Other operating environment patterns:** Reference device and OS usability patterns, adapted to project needs.
- **N-19-06 — Portable specialization:** Extract reusable behavior/contract after proof on first target; choose second surface and test.

## Input switching and operating environment

- **CTL-001 — Input sources:** Receive keyboard and mouse reports over BLE.
- **CTL-002 — Destination selection:** Select local Tab5 and either or both authorized remote BLE HID hosts; UI labels are replaceable.
- **CTL-003 — Outbound HID:** Present keyboard and mouse input to authorized BLE HID hosts; verify each host and concurrent interoperability independently.
- **CTL-004 — Availability:** Distinguish connected, paired but disconnected, discoverable, and unavailable states where observable.
- **CTL-005 — Bond lifecycle:** Pair, authorize, retain and revoke bonds; decide reconnection and reset policy.
- **CTL-006 — Switch safety:** Clear held keys and buttons on switch, disconnect or error; do not replay stale events.
- **CTL-007 — Multiple links:** Test two inbound HID devices alongside at least one outbound HID host using the hosted C6.
- **CTL-008 — Local input:** Route to the Tab5 UI when selected; specify navigation and touch priority.
- **CTL-009 — Radio coexistence:** Measure BLE/Wi-Fi contention, link limits, latency, power and recovery.
- **CTL-010 — Desktop companion:** A native C companion is an optional extension; select the OS and architecture toolchain only when the project requires one.
- **CTL-011 — Clipboard:** Local history and possible sharing are later concerns, with sensitive-content controls.
- **CTL-012 — Service sessions:** Diagnose timeout, reconnection and credential lifecycle without storing secrets in project documents.
- **CTL-013 — Infrastructure:** Local or remote build hosts, version control, hosted services and command bridges are optional; verify authorization and service state.
- **CTL-014 — Peripheral identification:** Identify each actual keyboard and mouse; verify BLE HID mode, report map and security behavior.
- **CTL-015 — Display variant:** Verify the actual panel, touch controller, board assembly and correct BSP driver behavior.
- **CTL-016 — Host compatibility:** Verify each selected host OS and version, pairing, reconnect and lock-screen behavior.
- **CTL-017 — Flash protection:** Determine verified backup, restore and device recovery before any firmware flashing or storage changes.
- **CTL-018 — Delivery evidence:** Track host tests, target builds, artifact checks and physical results separately.
- **CTL-019 — Product scope:** Decide which broader OS and ecosystem concepts belong in the initial release.
- **CTL-020 — SDK and licensing:** Choose supported SDK versions and review third-party and source-code licenses before adoption.
