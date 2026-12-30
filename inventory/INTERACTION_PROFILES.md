# Interaction and presentation option catalog

Design options for input, navigation, accessibility, visualization, workspaces and interaction profiles. Choose a subset that matches a project; each option needs its own behavior, target support and fallback. These are not mandated controls, APIs or accepted profiles.

## Input

- **UX-001 — Touch recognition / tap count/window; hold threshold; drag slop:** single/double/triple, release/deferred, long-press, repeated, monotonic duration, movement cancel.
- **UX-002 — Touch motion / swipe/flick/pan, multi-touch:** axis lock, distance/velocity, edge/corner, pinch/spread, rotation, finger count, concurrent exclusivity.
- **UX-003 — Hardware mapping / physical input selection:** press/release/hold/chord, debounce/repeat, external device binding, reported event support.
- **UX-004 — Routing / target and priorities:** focus, pointer target, selection, workspace, gesture arena; explicit tie-break/lock.
- **UX-005 — Fallback / alternative and conflict:** keyboard, pointer, directional scan, on-screen command; report unsupported.

## Keyboard

- **UX-006 — Layout / groups, size, position:** rows, grids, split, compact, one-hand, numeric, command palette.
- **UX-007 — Key / output and appearance:** character/string, symbolic host key, semantic action, layer switch; label/icon/size/color.
- **UX-008 — Modifier / lifetime:** hold, toggle, sticky, one-shot; release/timeout/reset.
- **UX-009 — Composition / language/entry:** locale, dead-key, candidate, direction, grapheme edit, suggestions where supported.
- **UX-010 — Context / field/target eligibility:** text, numeric, confidential, search, remote host; exact target and fallback keyboard.

## Pointer

- **UX-011 — Movement / speed/precision:** acceleration curve, sensitivity, smoothing, fine control and relative/absolute supported mode.
- **UX-012 — Cursor / presentation:** shape, visibility, size, contrast, auto-hide, target snap where accessible.
- **UX-013 — Buttons / primary/secondary/wheel:** swapped mapping, click/hold, middle/back/forward, scroll momentum.
- **UX-014 — Hover / dwell/preview:** disabled, tooltip, inspect, dwell activation with cancel, touch/key alternatives.
- **UX-015 — Mapping / orientation/region:** logical coordinates, screen edge, touchpad area, external pointer bounds.

## Selection

- **UX-016 — Mode / cardinality:** single, multi, range, toggle, page/query, explicit selection basket.
- **UX-017 — Scope / lifetime:** current view, collection, Workspace, approved cross-collection, session.
- **UX-018 — Retention / view/filter changes:** preserve identity, visible only, show excluded count, explicit clear.
- **UX-019 — Control / selection activation:** tap, checkbox, secondary, keyboard space, drag range, query.
- **UX-020 — Display/actions / state/target set:** outline/icon/count; intersection of compatible actions, per-target receipt.

## Focus

- **UX-021 — Traversal / order:** logical order, directional/spatial, group, wrap, scan, skip ineligible.
- **UX-022 — Entry / default recipient:** first eligible, remembered identity, text field, no initial focus.
- **UX-023 — Modal / containment/return:** trap within active modal, explicit back/cancel, restore prior valid target.
- **UX-024 — Visibility / indicator:** outline, contrast, thickness, animation reduced, assistive state.
- **UX-025 — Change / follow:** explicit select, keyboard, pointer optional, restore after view change.

## Context

- **UX-026 — Source / target:** follow selection, focus, pinned Thing, type, collection, workspace.
- **UX-027 — Availability / display:** compatible only, show disabled+reason, suggest substitute, hidden ordinary.
- **UX-028 — Organization / order/group:** domain, priority, favorite, recent, alphabet, manual hierarchy.
- **UX-029 — Form / placement:** floating, docked, bottom sheet, inline, grid, radial, full-screen, command palette.
- **UX-030 — Persistence / lifecycle:** sticky, context-dependent, triggered, timeout, manual toggles and accessible restore.

## Command

- **UX-031 — Invocation / surface:** button, shortcut, keyboard layer, menu, palette, gesture, supported switch.
- **UX-032 — Binding / contract:** direct operation, parameter form, semantically equivalent provider, explicit workflow.
- **UX-033 — Sequencing / action flow:** ordered, conditional, bounded repeats, cancel on failure, independent results.
- **UX-034 — Scope / target:** current selection, explicit target ref, user-chosen pick, context snapshot.
- **UX-035 — Feedback / external effects:** preview, confirm where necessary, status, receipt, partial/unknown, retry policy.

## Navigation

- **UX-036 — Structure / navigation style:** breadcrumb, sidebar, tabs, tree, launcher, search, favorites, recents.
- **UX-037 — Motion / transitions:** instant, slide, fade, reduced motion, direct return, split view.
- **UX-038 — History / restoration:** previous/next context, scroll anchor, selection/focus, bounded/lifetime.
- **UX-039 — Entry/exit / route:** home, switcher, open detail, close, recovery, draft warning.
- **UX-040 — Shortcuts / mappings:** edge gesture, key, touch control, command; non-hover path.

## Visualization

- **UX-041 — Eligibility / required role/properties:** list, table, gallery, tree, map, timeline, chart, graph, board, canvas, inspector.
- **UX-042 — Preference / scope:** preferred by collection, type, workspace, app; user lock; per-view override.
- **UX-043 — Exposure / visibility:** pin preferred, show allowed choices, hide optional, manage hidden.
- **UX-044 — Switching / affordance:** tabs, toolbar, gesture, context menu, palette, keyboard.
- **UX-045 — State / projection:** selection preservation, scroll/zoom, empty/unknown/partial, compatible fallback.

## Organization

- **UX-046 — Population / source:** collection/membership, typed query, saved relation traversal, authorized index.
- **UX-047 — Sort / comparison:** property, ascending/descending, natural/numeric/time, locale, secondary criteria, stable fallback.
- **UX-048 — Group / bucket:** type/tag/date/range, parent, relationship, source, status, nested/overlap.
- **UX-049 — Filter / conditions:** include/exclude, range, Boolean, existence, search, archived, permitted spatial/time.
- **UX-050 — Rank / pin/order:** manual rank, favorite bucket, per-group, partial scan status, display versus committed reorder.

## Layout

- **UX-051 — Regions / docking:** top/bottom, left/right, center, overlay, floating.
- **UX-052 — Container / structure:** row/column, grid, stack, split, tabs, scroll, responsive.
- **UX-053 — Size / constraints:** fixed/relative/content, min/max, aspect ratio, spacing/alignment.
- **UX-054 — Adaptation / overflow:** wrap, scroll, collapse, paginate, reflow, orientation.
- **UX-055 — Coordination / linked views:** shared selection, synchronized scroll, drag/resize, state restore.

## Display

- **UX-056 — Theme / palette:** light/dark, custom tokens, semantic indicator colors and noncolor alternatives.
- **UX-057 — Type / font/text:** family, size, weight, scale, line height, wrap/truncate, direction.
- **UX-058 — Geometry / shape:** radius, border, shadow, padding, icon scale, touch target.
- **UX-059 — Density / spacing:** compact/comfortable/spacious/adaptive, control grouping.
- **UX-060 — Surface / orientation/output:** supported rotation/lock, brightness as authorized device setting, reduced motion.

## Workspace

- **UX-061 — Arrangement / parts:** favorite app(s), panels, saved queries, keyboard surfaces, command strips.
- **UX-062 — Membership / binding:** references, declared materialization, independent instances, scoped association.
- **UX-063 — Visibility / exposure:** pin, hide, reveal, collapse, global vs workspace.
- **UX-064 — Restoration / state:** session view, focus, scroll, optional persisted drafts separately.
- **UX-065 — Variants / reuse:** duplicate arrangement, import/export, selective reference/clone, review dependencies.

## Feedback

- **UX-066 — Interaction / response:** highlight, outline, progress, recognized/canceled cue.
- **UX-067 — Operation / state:** running, success, partial, failed, denied, unavailable, unknown.
- **UX-068 — Media / output:** visual, audio tone, vibration only supported; volume/quiet preference.
- **UX-069 — Timing / duration:** immediate, persistent, timed, user dismiss, rate-limited ordinary.
- **UX-070 — Accessibility / alternatives:** readable text, assistive cues, contrast, no sound-only or color-only essential status.

## Notification

- **UX-071 — Delivery / surface:** status strip, drawer, toast, inbox, contextual indicator, accessible alternative.
- **UX-072 — Priority / policy:** ordinary/silent, timed, pinned, urgent where required; safety and recording cues not suppressed.
- **UX-073 — Organization / grouping:** source/event, duplicate collapse, threshold, category.
- **UX-074 — History / retention:** transient, bounded log, user review, redacted export.
- **UX-075 — Action / controls:** inspect, acknowledge, snooze, open related Thing; scoped dispatch, no action by displaying.

## Accessibility

- **UX-076 — Visual / legibility:** large text, contrast, magnifier/zoom, scalable control, noncolor states.
- **UX-077 — Motor / target/gesture:** size, dwell, switch scan, one-hand, non-complex gestures, larger tolerance.
- **UX-078 — Keyboard / traversal:** logical focus, alternate command keys, no gesture-only entry.
- **UX-079 — Sensory / feedback:** visual/sound where supported, reduced motion, readable status.
- **UX-080 — Recovery / independent route:** known-good home/exit/show controls, profile rollback, fallback keyboard.

## Text editing

- **UX-081 — Cursor / movement:** character/grapheme, word, line, home/end, selection.
- **UX-082 — Editing / history:** undo grouping, redo, paste/cut, replace, multiline, indentation.
- **UX-083 — Composition / mode:** plain/rich if supported, locale, candidates, confirmation.
- **UX-084 — Confidentiality / field policy:** masking, disable suggestions/logging, restricted clipboard/host.
- **UX-085 — Save / command mapping:** save draft, commit, save and return, validation result, failure preserves draft.

## Capture

- **UX-086 — Trigger / input:** hold/release, tap toggle, configured button, keyboard, explicit command.
- **UX-087 — Source / provider:** manual text, local mic/camera, sensor, permitted external, file/reference.
- **UX-088 — Options / format/review:** declared quality/duration, immediate/review, optional preview, cancel.
- **UX-089 — Destination / context:** journal/inbox/selected Thing/collection; declared store and fallback choice.
- **UX-090 — Completion / feedback/association:** verified artifact, publication/link status, return, pending retry, optional transcription.

## Privacy

- **UX-091 — Screen / exposure:** metadata/detail hide, private overlays, lock state, redaction.
- **UX-092 — Input / history:** suppress sensitive suggestions, clipboard rules, omit keystrokes.
- **UX-093 — Capture / indicators:** mandatory visible and accessible recording state; local-only preference.
- **UX-094 — Sharing / export:** selected fields, redacted copies, inspect destination, explicit consent.
- **UX-095 — Retention / preference:** review duration, local cache cleanup, backup scope; policy/custody govern actual deletion.

## Automation

- **UX-096 — Trigger / initiation:** explicit action, event, time condition, bounded provider state.
- **UX-097 — Condition / scope:** type/state/time, context, declared availability; read-only evaluation.
- **UX-098 — Steps / flow:** sequence, conditional, bounded iterations/retries, explicit confirmation.
- **UX-099 — Lifecycle / cancellation:** deadline, interruption, leave context, background authorization, status.
- **UX-100 — Evidence / receipt:** known steps/effects, failure, pending, partial; redacted trace not raw private data.

## Device

- **UX-101 — Input/output / mapping:** physical controls, touch/pointer, supported audio/camera/sensor.
- **UX-102 — Display / orientation:** manual rotation, supported adaptive orientation, calibration if verified.
- **UX-103 — Power / behavior:** dim/sleep/wake, safe capture finalization, power-aware quality.
- **UX-104 — Peripheral / selection:** device identity, connection roles, preference and unavailable state.
- **UX-105 — Portability / adaptation:** intent mapping vs physical encoding, explicit unsupported setting.

## Resource

- **UX-106 — Memory / quality/cache:** lazy/evict, bounded thumbnails, screen buffer, max collection page.
- **UX-107 — Compute / priority:** interactive foreground, bounded background, pause optional work.
- **UX-108 — Media / quality:** supported sample rate/resolution, stream to storage, preview.
- **UX-109 — Storage / destination:** chosen store, declared quotas, full/unavailable behavior, no silent diversion.
- **UX-110 — External / delegation:** local-only, ask, permitted provider, timeout/cancel, no automatic upload.

## Session

- **UX-111 — Start / context:** chosen home, last valid workspace, default keyboard/profile.
- **UX-112 — Switching / retention:** focus, selection, scroll, filters, RAM draft, durable checkpoint where supported.
- **UX-113 — Background / lifecycle:** explicit task authorization, pause, cancel, continue with indicator/lease.
- **UX-114 — Exit / unsaved state:** prompt, save where allowed, retain draft, cancel/discard explicitly.
- **UX-115 — Restore / failure:** validate current refs/resource, stale report, safe baseline, clear selected settings.

## Discovery

- **UX-116 — Search / coverage:** permitted title/metadata/relations, facets, local index, query caps.
- **UX-117 — Catalog / exposure:** favorites, installed, compatible, available, catalog-only, include hidden.
- **UX-118 — Context / offers:** relevant operations, pinned shortcuts, excluded/incompatible reason.
- **UX-119 — Management / depth:** edit mode, Thing Inspector, advanced definition browser, accessible alternatives.
- **UX-120 — Reuse / templates:** saved configurations, provenance, compatibility, optional dependencies and import review.

