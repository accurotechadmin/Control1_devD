# Environmental and ecosystem resources

Resources that may be useful to a Tab5 developer; this is a design and integration menu, not an inventory of provisioned services or dependencies. External datasets and services need explicit suitability, license and access review. No external service is required for an offline app.

## Data resource

- **RES-001 — Model / system definition / template:** Reusable specifications, chosen relationships, realization and derivation; do not conflate with working implementation.
- **RES-002 — Reference / anchors / annotations:** Text spans, physical and virtual anchors, observations and receipts; access, copy and revision independent.
- **RES-003 — Graph / knowledge navigation:** Qualified relationship records, direction and alternative projections; grouping doesn't grant authority.
- **RES-004 — Support profile / compatibility matrix:** Outcome equivalence, OS/browser/device/input/AT/conditions, versioned evidence and explicit gaps.
- **RES-005 — Identity / credential stores:** Thing IDs, human/device/app identities and credential lifecycle separate; no credential values collected.
- **RES-006 — Release and package schemas:** Versioned app records, release metadata, observation and package validation.
- **RES-007 — Workspace / Object / lineage:** Parent Thing metadata and independently identified Object Things, copies vs references, custody and permissions.
- **RES-008 — Immutable artifact / backup vault:** Hash-addressed data and versioned backup workflow, assumptions and boundaries need verified host/target semantics.
- **RES-009 — Offline synchronization / conflict:** Queueing, custody, reconciliation, version, conflict and backup are separate future designs.
- **RES-010 — Interaction profiles:** Versioned configurable input/presentation/interaction rule sets, activation/rollback and protected actions.
- **RES-011 — Serial / USB / TCP / HTTP / HTTPS:** Transport families referenced; physical pairing, authentication and session ownership distinct.
- **RES-012 — Wi-Fi / Bluetooth / BLE HID:** Provider capabilities, scope and user-approved peer identity, not automatic remote trust.
- **RES-013 — Device-to-device exchange:** Explicit pairing, authenticated peer, bounded operations, ownership, receipts, compatibility and cancellation.
- **RES-014 — Video / image / audio asset formats:** Asset paths and license status matter; individual codec support or legal rights are not granted by presence.
- **RES-065 — Thing catalog and schema registry:** Machine-readable definition registry and fixture; IDs, revisions and relations treated distinct.
- **RES-066 — Associative concept atlas:** General-purpose source-backed navigation graph, editorial groupings and qualified semantic edges.
- **RES-067 — Claim ledger and document register:** Administrative governance, claims and artifact ownership; reference source control not automatic new project law.
- **RES-068 — Documentation and evergreen artifacts:** Source-linked decision, concern scope, freshness, review and retirement.

## Surface

- **RES-015 — Windows PC:** Native desktop workspace and system-integrated utility; user-approved scopes and Windows adapters.
- **RES-016 — Windows device manager:** Proposed .exe for discovery, status, transfer, staging, diagnosis and recovery; separate host consent and device consent.
- **RES-017 — Windows Explorer:** Explicit opt-in PC directory sharing, file context/navigation and scoped roots; not arbitrary remote access.
- **RES-018 — Android phone:** Native mobile workspace or companion; validate platform permissions and supported transport.
- **RES-019 — Android Chrome:** Paired remote browser renderer for reference Studio Full mode; screenshot and input relay, not native browser.
- **RES-020 — Chrome extension:** Browser popup or side panel, isolated page context and optional ecosystem integration.
- **RES-021 — PHP/Python web surfaces:** Responsive HTML/CSS/JS front end with server-side services; select target form factors and test them.
- **RES-022 — Responsive desktop browser:** Window resize, zoom, keyboard/pointer, content reflow, permission/identity preservation.
- **RES-023 — Phone / tablet web:** Portrait/landscape, keyboard overlays and touch; exact OS/browser/device support must be verified.
- **RES-024 — Foldable / hinged / cutout device:** Conditional evaluation targets, not confirmed maintained devices.
- **RES-025 — External display / embedded webview:** Relevant only if supported profile selected; host authority not inherited.
- **RES-026 — Ultrawide and split-screen:** Responsive stress cases rather than named hardware support guarantees.
- **RES-027 — Assistive technology:** Screen readers, switch access, voice, keyboard-only, touch alternatives, reduced motion and forced colors.

## External device

- **RES-028 — Windows PC / laptop:** Host file share, USB and Wi-Fi management; actual machine models unspecified.
- **RES-029 — Android phone / tablet:** Independent BLE scan, serial terminal and Chrome companion; device models/support unverified.
- **RES-030 — Physical keyboard / BLE keyboard:** Peripheral discovery and independent recognition; unknown receiver protocols are not guaranteed.
- **RES-031 — BLE mouse and keyboard:** Standard HID peer, pairing, report parsing and disconnect lifecycle; per-device evidence pending.
- **RES-032 — USB flash drives / media:** External media through scoped host/storage adapters; actual filesystem and compatibility evidence distinct.
- **RES-033 — PC share / NAS-like storage:** Logically distinct provider; no universal network share support claimed.

## Host

- **RES-034 — Self-hosted services:** Optional authenticated management, storage, rendering, job and messaging services; separate deployment and build responsibilities.
- **RES-035 — Shared hosting profile:** Modest PHP services that fit host limits; workers may be unavailable.
- **RES-036 — Managed server / worker profile:** Explicit separate resource-intensive workers and job queue, capability discovery and deployment constraints.
- **RES-037 — Remote renderer:** Compare local constrained HTML, remote and hybrid render models; remote sessions and private content require boundaries.
- **RES-038 — Home-server storage provider:** Independent server-backed repository and user-approved transfers; not automatic custody of local stores.
- **RES-039 — Device management web UI:** Online/offline status, last seen, storage, pending actions, receipts and conflict dialogs.
- **RES-040 — Device API and enrollment:** Versioned service discovery, identity separate from human/app/Thing, enrollment, TLS, credential renewal/revocation.
- **RES-041 — Job service / queue:** Explicit jobs, outbound polling where needed, expiry, cancellation, idempotency, failure, receipts.
- **RES-042 — Messaging hub:** Messaging as an optional service; define identity, access, privacy and moderation.
- **RES-043 — Catalog preview site:** Static catalog HTML/CSS/JS, generated data; separate from proposed community PHP server.
- **RES-044 — Community website:** Proposed server-rendered PHP catalog, filters, public-safe projection, limited approved downloads.
- **RES-045 — Community publisher / reviewer:** Staged private submission, review, quarantine, moderation, appeal, revocation and approved release.
- **RES-046 — PDO / SQLite catalog storage:** JSON read-only MVP vs SQLite or hosting-compatible PDO DB for later accounts/reviews; no public write path implied.
- **RES-047 — Port companion and browser relay:** Peer Android Chrome renderer and USB/Wi-Fi interactions; distinction between existing reader, screen relay and future full browser.
- **RES-048 — Python web sensor:** HTTP(S) fetch, text extraction and bounded serial observation import using requests/BeautifulSoup/pyserial.
- **RES-049 — Python transfer utilities:** Host file transfer and wallpaper upload tools; explicit scope and artifact verification needed.
- **RES-050 — Ubuntu build host:** A local or remote Ubuntu host with Git, Python, C/C++, CMake and Ninja can build pinned ESP-IDF applications; isolate its build and service roles.
- **RES-051 — Scoped command bridge:** An optional authenticated automation bridge can invoke preconfigured build and inspection commands; verify command contents, concurrency and rate limits.
- **RES-052 — GitHub:** Private repositories, main and candidate branches; build sources tracked and pinned.
- **RES-053 — GitHub Actions:** CI checks/builds/review artifacts, not physical acceptance. Distinguish workflow specs from actual runs.
- **RES-054 — Host simulation:** display prototype and fake providers to separate host logic tests from physical diagnostics.
- **RES-055 — Host data pack compiler:** Independent Python/SQLite compiler for authorized reference datasets; synthetic fixtures and immutable snapshot generation.
- **RES-056 — Host data pack reader and benchmark:** Query and verify generated snapshot; synthetic benchmark; no real data included.
- **RES-057 — Model schema validator:** Python draft schema and referential integrity validation; test model and fixture operations.
- **RES-058 — Semantic contract verifier:** Finite state model contracts, check implementation and report; not proof of all runtime semantics.
- **RES-059 — Authority and source audit tools:** Source authority review, registry ownership, source audits, source supplement, planner tests.
- **RES-060 — Frame-generation pipeline:** Playwright Chromium renders SVG color cycle to JPEG startup frames; host-side, not SVG execution on target.
- **RES-061 — Package layout verification:** Cross-check generated layout and exact binary component bytes; no deployment inferred.
- **RES-062 — ESP-IDF toolchain:** Native build tooling, lockfiles, CMake, firmware build candidates; version recorded per source.
- **RES-063 — Arduino / PlatformIO:** Embedded development toolchain, package/tool version drift and pinned dependencies; host reproducibility separate.
- **RES-064 — Planning questionnaire:** Dependency-free PHP 7.4+ and JS app; conditional planning questions, browser localStorage, JSON export, print; not installer.

## Ecosystem

- **RES-069 — Ecosystem catalog:** Central catalog of identified Things across systems, with unresolved governance, permissions, access and identity.

## Product

- **RES-070 — Text and annotation workspace:** Independent annotation and note-taking product; contexts, text or object anchors, tags, social interaction and optional integration.
- **RES-071 — Cross-device workspace and manager:** Ecosystem-of-ecosystems presentation; one-stop Windows/mobile and expanded web experience, with named products still independent.
- **RES-072 — Document stewardship workspace:** Documentation and logging I/O: intake, update, retirement, evergreen monitoring, provenance and audit.
- **RES-073 — Sensor analysis workspace:** Noise-to-signal processor across sensors, documents, analogue/digital input and web observations.
- **RES-074 — Activity interpretation workspace:** Interpretive language/vocabulary generator; temporal event labeling, human review and provenance.
- **RES-075 — Browser and annotation interface:** XT interaction on Browser and web browser; content navigation separate from domain identity, permissions and data.

## External resource

- **RES-076 — Scryfall bulk snapshots:** Oracle Cards, All Cards, Rulings, Sets; explicitly obtained only, reviewed rights and provenance.
- **RES-077 — MTGJSON AllPrintings:** Optional cross-ID and disagreement source; no replacement for primary data.
- **RES-078 — Wizards fan-content policy:** Referenced rights review; no legal or distribution permission asserted.
- **RES-079 — WCAG accessibility guidance:** reference project baseline WCAG 2.2 AA; cited requirements not an independent conformance or current standards audit.
- **RES-080 — Open-source libraries upstream:** Third-party licenses, attribution and versions tied to exact source, not presumed redistribution rights.

