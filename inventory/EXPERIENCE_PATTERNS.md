# Experience and platform design patterns

Ideas for an original embedded user experience gathered as general design possibilities. They do not specify a look or require feature parity with any particular commercial product. Evaluate whether each pattern has value on a small touchscreen, physical keyboard, pointer, or external surface.

## Accessibility

- **EXP-001 — Offer optional cognitive-accessible profiles:** Example design pattern: Assistive Access supplies a simplified interaction profile.
- **EXP-002 — Design semantic focus and alternate gestures:** Example design pattern: VoiceOver, switches and touch accommodations provide alternatives.
- **EXP-011 — Expose semantic roles and actions:** Example design pattern: VoiceOver and zoom provide alternative interaction.
- **EXP-021 — Preserve navigation if a gesture is unavailable:** Example design pattern: Accessibility settings adapt interaction.
- **EXP-027 — Expose names, roles, actions and focus for each component:** Example design pattern: Semantic UI tree and alternative input/output.
- **EXP-048 — Make essential controls adaptable and recoverable:** Example design pattern: Accessibility Menu presents larger system controls.
- **EXP-057 — Offer discoverable setup and alternate input paths:** Example design pattern: Screen reader, magnification and switch access are available.
- **EXP-058 — Treat tactile output as a capability with compatibility checks:** Example design pattern: Refreshable braille displays support tactile output.
- **EXP-064 — Make support part of shell and application contracts:** Example design pattern: System settings centralize assistive controls.
- **EXP-065 — Provide recovery from unusable display settings:** Example design pattern: Color filters and accessibility shortcuts.

## Attention

- **EXP-003 — Separate event collection and interruption policy:** Example design pattern: Focus and notification controls reduce interruptions.
- **EXP-004 — Protect sensitive previews on locked surfaces:** Example design pattern: Lock screen surfaces selected information.
- **EXP-022 — Respect quiet mode and sensitive data:** Example design pattern: Wrist notifications offer brief actions.
- **EXP-040 — Offer source policy and a clear alert history:** Example design pattern: Notification list and do-not-disturb controls.
- **EXP-049 — Provide quieting, source controls and privacy:** Example design pattern: Notification shade collects alerts.

## Controls

- **EXP-005 — Offer accessible scoped controls while working:** Example design pattern: Control Center offers quick controls.
- **EXP-041 — Make controls consistent and device-aware:** Example design pattern: System menu groups network, sound and battery controls.
- **EXP-051 — Provide customizable controls with keyboard and assistive alternatives:** Example design pattern: Quick Settings is accessible from other screens.
- **EXP-052 — Provide equivalent non-touch access:** Example design pattern: Long-press a tile for details.

## Cross-device

- **EXP-006 — Require compatibility and clear trust settings:** Example design pattern: Handoff and shared clipboard connect supported devices.
- **EXP-012 — Make handoff opt-in and expose trust and compatibility:** Example design pattern: Continuity carries selected work across supported devices.
- **EXP-023 — Explain pairing and standalone limitations:** Example design pattern: A companion phone supports setup and shared context.
- **EXP-062 — Require pairing and show permission and connection state:** Example design pattern: Phone Hub connects supported phone features.
- **EXP-063 — Protect previews and identify source device:** Example design pattern: Phone notifications and recent content can appear.
- **EXP-079 — Show discovery, trust and disconnect behavior:** Example design pattern: Supported wired or wireless display connections.

## Input and editing

- **EXP-007 — Preserve focus and composing text during changes:** Example design pattern: Text selection and dictation support multiple inputs.
- **EXP-015 — Offer replaceable input services with contextual settings:** Example design pattern: System text input tools are shared.
- **EXP-024 — Model input capabilities independently of app logic:** Example design pattern: Touch, crown, voice and assistive options provide alternatives.
- **EXP-044 — Provide keyboard and assistive equivalents:** Example design pattern: Context menus expose actions near a selection.
- **EXP-053 — Check compatibility, focus and in-flight text before switching:** Example design pattern: Replaceable input methods offer keyboard alternatives.
- **EXP-067 — Define sensitive retention, paste authority and clearing:** Example design pattern: Clipboard history recalls copied items.
- **EXP-068 — Provide discoverable remappable bindings and conflict handling:** Example design pattern: Common keyboard shortcuts recur across apps.
- **EXP-075 — Support mapping and accessible fallback where possible:** Example design pattern: Handheld controls offer alternatives to keyboard and mouse.
- **EXP-080 — Expose input routing and alternatives:** Example design pattern: A supported phone can act as touchpad or keyboard.

## Navigation

- **EXP-008 — Allow personalization with a reliable escape route:** Example design pattern: Home screens and widgets collect common actions.
- **EXP-016 — Keep identity distinct from path or icon:** Example design pattern: Finder and desktop organize files and apps.
- **EXP-017 — Offer favorites and clear running state:** Example design pattern: Dock offers quick application access.
- **EXP-045 — Offer an overview without making it the only path:** Example design pattern: Activities combines search, windows and launch.
- **EXP-054 — Allow modular user-selected widgets within resource limits:** Example design pattern: Home screens and widgets expose common actions.
- **EXP-055 — Distinguish task identity from visible cards:** Example design pattern: Overview presents recent tasks as cards.
- **EXP-056 — Keep back separate from undo and consequential action replay:** Example design pattern: System back supplies consistent return.
- **EXP-069 — Offer a common launcher and permission-aware search:** Example design pattern: Start and search provide entry points.
- **EXP-076 — Use focus navigation and clear button prompts:** Example design pattern: Controller-friendly home screens launch software.
- **EXP-088 — Offer accessible inspect, open and return actions:** Example design pattern: Open icons into windows.

## Privacy

- **EXP-009 — Separate discovery, request, grant and revocation:** Example design pattern: Permission and privacy controls govern sensitive access.

## Workspace

- **EXP-010 — Adapt shared concepts to touch and larger screens:** Example design pattern: iPad multitasking arranges app windows.
- **EXP-020 — Preserve focus and context across changes:** Example design pattern: Multiple desktops group windows and activities.
- **EXP-047 — Distinguish workspace, app instance and custody:** Example design pattern: Workspaces group windows by task.
- **EXP-070 — Preserve workspace context and a clear return path:** Example design pattern: Task View and virtual desktops organize windows.
- **EXP-071 — Provide optional tiling suited to the surface and input:** Example design pattern: Snap layouts and Snap Assist arrange windows.
- **EXP-072 — Provide a predictable accessible task switcher:** Example design pattern: Alt+Tab cycles running tasks.
- **EXP-083 — Avoid assuming identical behavior on every model:** Example design pattern: Workspaces group active applications.
- **EXP-084 — Disclose applications that cannot resize:** Example design pattern: Resizable windows enable multitasking.
- **EXP-089 — Use recognizable things and operations without requiring an office metaphor:** Example design pattern: Desktop with recognizable document, folder and resource icons.
- **EXP-090 — Treat position as workspace association, not ownership:** Example design pattern: Arrange and group objects on a persistent surface.

## Data and files

- **EXP-013 — Offer safe read-only previews with fallback:** Example design pattern: Quick Look previews content.
- **EXP-030 — Define custody, grants, cancellation and partial failures:** Example design pattern: Shared picker and brokered open/save.
- **EXP-085 — Separate grouping, custody and permissions:** Example design pattern: Folders and file drawers organize documents.

## Discovery

- **EXP-014 — Index authorized data and disclose stale results:** Example design pattern: Spotlight finds and launches content.
- **EXP-087 — Show type, authority and availability in the catalog:** Example design pattern: A directory offers available resources.

## Recovery

- **EXP-018 — Specify scope, retention and tested restore:** Example design pattern: Time Machine supports backup and restoration.
- **EXP-036 — Do not equate undo with backup; verify restore outcomes:** Example design pattern: Version history, backup and restore.

## Sharing

- **EXP-019 — Explain custody and permissions before disclosure:** Example design pattern: System sharing offers common destinations.

## Power

- **EXP-025 — Design for intermittent interaction and scarce energy:** Example design pattern: Wake and screen activity fit battery constraints.

## Surface adaptation

- **EXP-026 — Adapt information density to a small display:** Example design pattern: Watch faces and complications offer glanceable information.
- **EXP-078 — Reflow and preserve work when input or display changes:** Example design pattern: Portable and external-display modes support different settings.
- **EXP-081 — Treat surface profile and app compatibility explicitly:** Example design pattern: DeX provides a desktop-style workspace on supported displays.
- **EXP-082 — Report per-display settings and migration limitations:** Example design pattern: External-display settings vary by display and release.

## Configuration

- **EXP-028 — Show effective selection and source; precedence remains open:** Example design pattern: General defaults with contextual overrides.

## Connectivity

- **EXP-029 — Show local, pending, conflict and retry states:** Example design pattern: Offline queues and conflict-aware reconciliation.
- **EXP-050 — Show queued, stale, conflict and failed states:** Example design pattern: Offline-first patterns support local work and later reconciliation.
- **EXP-061 — Provide understandable offline and reconnection states:** Example design pattern: Connected experiences depend on account and network state.

## Definitions and composition

- **EXP-031 — Record exact references, compatibility and evidence; schema remains open:** Example design pattern: Model definition to system definition to realization.

## Extensibility

- **EXP-032 — Declare compatibility, ownership, lifecycle and failure:** Example design pattern: Replaceable providers behind contracts.

## History

- **EXP-033 — Explain irreversible effects and avoid replay on back:** Example design pattern: Separate navigation history from undo and redo.

## Identity and catalog

- **EXP-034 — Design issuance, collision recovery, privacy and resolution:** Example design pattern: Stable identity and discoverable descriptions.

## Observability

- **EXP-035 — Redact private data and distinguish failure causes:** Example design pattern: Health and diagnostics for users and maintainers.

## Security and privacy

- **EXP-037 — Inspection or catalog listing does not grant target access:** Example design pattern: Scoped access, revocation and permission review.

## Sessions and power

- **EXP-038 — A hidden view is not necessarily a stopped task:** Example design pattern: Independent task and session lifecycles.
- **EXP-046 — Define lifecycle independently of visual focus:** Example design pattern: Session management tracks users and power actions.
- **EXP-077 — Specify what survives interruption and recovery:** Example design pattern: Sleep and resume support return to play.

## Applications

- **EXP-039 — Use narrow capability-mediated interfaces where supported:** Example design pattern: Portals broker host file and print interactions.
- **EXP-060 — State offline availability and host restrictions:** Example design pattern: Web-centered apps share a browser-oriented environment.

## Customization

- **EXP-042 — Separate appearance from functionality and accessibility:** Example design pattern: KDE themes change whole or partial appearance sets.
- **EXP-043 — Offer safe reset and assess extension trust:** Example design pattern: Panels and widgets support configurable layouts.

## Accounts

- **EXP-059 — Show local versus synchronized settings and policy:** Example design pattern: Preferences may follow a user when sync is enabled.
- **EXP-073 — Distinguish user, device, account and app data:** Example design pattern: User profiles separate experiences and preferences.

## Capture

- **EXP-066 — Require scoped permission and visible capture state:** Example design pattern: Screen capture and recording shortcuts.

## Family and safety

- **EXP-074 — Define authority, exceptions and recovery:** Example design pattern: Parental controls support family configuration.

## Devices and output

- **EXP-086 — Expose availability and job outcomes without implying permission:** Example design pattern: Printers appear as desktop resources.

