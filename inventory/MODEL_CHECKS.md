# Model and contract investigation labels

Examples of bounded model-level investigations. Define the precise states, assumptions, transitions and invariants for each chosen model. A finite model check can only certify its stated abstraction; it cannot demonstrate driver behavior, physical isolation or product correctness.

## Reusable record boundaries

- **MOD-01 — Thing:** Identified, modular, configurable subject; base envelope; no assumed class hierarchy.
- **MOD-02 — ModelDefinition:** An identified reusable specification of a Thing representation and constraints. A model definition may itself have a versioned representation.
- **MOD-03 — WorkspaceObject:** Role constraint in addition to the primary definition; new ID, Parent Thing metadata and independent properties.
- **MOD-04 — Relation:** Independently identifiable typed association; no implication of permission, custody, deletion or equivalence.
- **MOD-05 — Workspace:** User-explorable context; membership is expressed by explicit Relation Things, not copied lists.
- **MOD-06 — Text:** Text content as an independently editable Thing, separate from appearance and control intent.
- **MOD-07 — UIElement:** Declarative interaction or presentation element; role is not implementation or access authority.
- **MOD-08 — Operation:** Declared intent for an independently identifiable operation; no implicit dispatch or implemented effects.
- **MOD-09 — Component:** Bounded system responsibility with declared role; not a mandated process, package or physical layer.
- **MOD-10 — TargetProfile:** Target-specific intended profile, separated from shared semantics and measured physical realization.

## Finite state investigations

- **FORM-01 — object copy:** Materialization, independent properties and revision, membership and lineage
- **FORM-02 — edit boundary:** Catalog visibility, discovery, selection, edit rights and protected realization
- **FORM-03 — operation admission:** Capability, permission, resource admission, observable operation lifecycle and event
- **FORM-04 — firmware intake:** Single payload abstract staging, classification, consent, install and recovery
- **FORM-05 — target connectivity:** Selected USB roles, actual capability, independent local boot and server service
- **FORM-06 — persistence outcome:** Editing, durable commit, presentation, and navigation versus history
- **FORM-07 — governance review:** Decision authority, evidence, detected conflict and review gate
- **FORM-08 — planner state:** Abstract questionnaire path, saved data and report projection
- **FORM-09 — identity authority:** Offline identity continuity, explicit authorized registered-server remapping
- **FORM-10 — app image boundary:** Independently packaged app lifecycle versus merged firmware realization
- **FORM-11 — detected media:** Two detected drives evaluated independently; aggregate boot blocker
- **FORM-12 — definition binding:** Reusable model/target template, explicit realization binding and independent selection
- **FORM-13 — surface projection:** Independent domain meaning, responsive adapter selection, and accessible observation

## Candidate invariants

- **INV-001 — object copy / An existing materialized Object has declared lineage:** An existing materialized Object has declared lineage.
- **INV-002 — object copy / Absent Object has no membership, lineage, grant or revised value in this abstraction:** Absent Object has no membership, lineage, grant or revised value in this abstraction.
- **INV-003 — edit boundary / Protected profile cannot undergo fixture managed edit:** Protected profile cannot undergo fixture managed edit.
- **INV-004 — edit boundary / No content modification without revision marker:** No content modification without revision marker.
- **INV-005 — operation admission / Abstract running state requires available authorized leased capability:** Abstract running state requires available authorized leased capability.
- **INV-006 — operation admission / One lease belongs to running operation:** One lease belongs to running operation.
- **INV-007 — operation admission / Result event distinct from execution:** Result event distinct from execution.
- **INV-008 — firmware intake / Updated image only after staged valid consented install, successful intake cleared and restart requested:** Updated image only after staged valid consented install, successful intake cleared and restart requested.
- **INV-009 — firmware intake / Incompatible candidate blocks normal boot:** Incompatible candidate blocks normal boot.
- **INV-010 — firmware intake / Rootos dialogue only for valid rootos candidate:** Rootos dialogue only for valid rootos candidate.
- **INV-011 — firmware intake / OS route on-device confirmation only for valid OS candidate:** OS route on-device confirmation only for valid OS candidate.
- **INV-012 — firmware intake / No candidate and no acknowledgement or update:** No candidate and no acknowledgement or update.
- **INV-013 — target connectivity / Connected assistance needs server and local boot:** Connected assistance needs server and local boot; local boot itself does not require server.
- **INV-014 — persistence outcome / Successful commit result corresponds to durable bit in this snapshot:** Successful commit result corresponds to durable bit in this snapshot.
- **INV-015 — governance review / Canon amendment requires owner authority:** Canon amendment requires owner authority.
- **INV-016 — governance review / Conflict tracked against drift:** Conflict tracked against drift.
- **INV-017 — governance review / Reviewed snapshot cannot still represent unacknowledged drift:** Reviewed snapshot cannot still represent unacknowledged drift.
- **INV-018 — planner state / Inactive child cannot be answered in normalized model:** Inactive child cannot be answered in normalized model.
- **INV-019 — planner state / Saved snapshot is previously valid:** Saved snapshot is previously valid.
- **INV-020 — identity authority / Replacement ID introduced only after registration:** Replacement ID introduced only after registration.
- **INV-021 — identity authority / Server authority decision only for registered subject in this model:** Server authority decision only for registered subject in this model.
- **INV-022 — app image boundary / Updated image requires abstract separately admitted image install:** Updated image requires abstract separately admitted image install.
- **INV-023 — app image boundary / Installed app requires abstract admitted app install:** Installed app requires abstract admitted app install.
- **INV-024 — detected media / Normal boot requires both known drives free of blockers:** Normal boot requires both known drives free of blockers.
- **INV-025 — definition binding / Realization binding and template reference are jointly selected:** Realization binding and template reference are jointly selected.

