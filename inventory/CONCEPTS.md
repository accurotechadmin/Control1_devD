# Concept and relationship vocabulary

A shared language for design, documentation and modeling. Terms describe meanings that a developer may use independently of a schema, database, UI or runtime. Distinct concepts can overlap in a given realization; these labels do not impose an ontology or production contract.

## Core vocabulary

- **CON-001 — Entity / thing:** A distinguishable physical, logical or conceptual thing, considered a conceptual object in the ecosystem.
- **CON-002 — Identity:** What uniquely distinguishes a thing in the intended ecosystem-wide catalog identity domain.
- **CON-003 — Type:** A semantic classification used to describe expected characteristics or behavior.
- **CON-004 — Value:** Information representing a characteristic, quantity or assertion in context.
- **CON-005 — Property:** Named semantic association between an entity and a value.
- **CON-006 — State:** Relevant condition of an entity at a point or interval; may comprise properties.
- **CON-007 — Relationship:** Typed association between entities or references, with direction and scope as needed.
- **CON-008 — Time:** Ordering and duration, possibly supplemented by calendar/wall time.
- **CON-009 — Intent:** Desired outcome expressed by a principal or a declared autonomous policy.
- **CON-010 — Action:** Defined operation that may produce a result and effects.
- **CON-011 — Event:** Statement of an occurrence, e.g. state transition, input or observed failure.
- **CON-012 — Result:** Report of an action or evaluation outcome.
- **CON-013 — Context:** Scoped circumstances relevant to meaning or operation (session, environment, selection, origin).
- **CON-014 — Constraint:** A limit, precondition, invariant or rule restricting legitimate states/actions.
- **CON-015 — Boundary:** Separation of roles, ownership, responsibility or authority.
- **CON-016 — Contract:** Agreed semantic rules between participants, including inputs, outputs, constraints, errors and version.
- **CON-017 — Interface:** Addressable surface of one or more contracts.
- **CON-018 — Component:** Identified thing with a bounded role that contains or composes things, including nested components and non-component assets.
- **CON-019 — Environment:** Host or context in which components operate, supplying substrate assumptions.
- **CON-020 — System:** Realized arrangement built according to a system definition, composed of things under applicable contracts and policies.
- **CON-021 — Dependency:** Requirement or optional reliance on a contract or component.
- **CON-022 — Principal:** Identifiable actor or authority subject (user, component or approved automation).
- **CON-023 — Policy:** Rules for permissible action, scope, priority, limits and handling conflicts.
- **CON-024 — Permission:** Authority for a specific kind/scope of action or access.
- **CON-025 — Grant:** Concrete authorization to a principal for scope, purpose and duration.
- **CON-026 — Resource:** Something used, consumed, shared, accessed or controlled under rules.
- **CON-027 — Capability:** Defined ability to perform a class of operation with declared limits.
- **CON-028 — Provider:** Participant implementing a capability contract using a resource or infrastructure.
- **CON-029 — Lease:** Scoped, revocable/expiring claim on resource use, where coordination requires it.
- **CON-030 — Service:** Cohesive reusable operation or stateful responsibility exposed by a contract.
- **CON-031 — Library:** Reusable technical operation or model callable without independent shared service ownership.
- **CON-032 — Application:** Component organized around a particular user/domain purpose.
- **CON-033 — Hub:** Interface/coordination component for discovery, navigation, interaction and workspaces.
- **CON-034 — Workspace:** Identified, user-explorable arrangement of tasks, app context and associated things for a purpose.
- **CON-035 — Session:** Bounded continuity of related activity and its context.
- **CON-036 — Task:** Unit of requested or ongoing work with progress/outcome/cancellation scope.
- **CON-037 — Lifecycle:** Valid states/transitions and resource cleanup for a component/session/task.
- **CON-038 — Request:** An expression of intent to invoke an action under contract.
- **CON-039 — Command:** Request representing an intentional instruction to effect change or conduct work.
- **CON-040 — Query:** Request for information without intended domain mutation.
- **CON-041 — Information record:** Bounded representation of information with declared type and meaning.
- **CON-042 — Reference:** Scoped designation of an entity or specific revision.
- **CON-043 — Revision:** Identified version or change in an entity's representation/claims.
- **CON-044 — Provenance:** Origin, method, time, transformation and evidence basis of information.
- **CON-045 — Observation:** Recorded claim about measured or reported phenomena with quality/source.
- **CON-046 — Interpretation:** Derived claim or classification from inputs and a method.
- **CON-047 — Correction:** Explicit change or alternative claim against an earlier claim.
- **CON-048 — Collection:** Ordered or unordered group of member references according to policy.
- **CON-049 — Transaction:** Defined boundary of coordinated changes with declared consistency/recovery.
- **CON-050 — Diagnostic:** Scoped operational evidence about state, limits and failures.
- **CON-051 — Configuration:** Named set of supported preferences, policy selections and component choices.
- **CON-052 — Extension:** Additive capability or semantics beyond a declared baseline.
- **CON-053 — Model profile:** Declared subset/combination of semantic contracts and optional requirements.
- **CON-054 — Evidence:** Traceable support for a claim, with scope and provenance.
- **CON-055 — Consent:** Informed, purpose-bound expression of authorization by an appropriate principal.
- **CON-056 — Model definition:** Identified specific specification that claiming or requiring things are intended to follow; template-like, not proof of implementation.
- **CON-057 — System definition:** Identified system specification composed from model definitions, declaring intended viable parts and contracts; viability requires evidence.
- **CON-058 — System realization:** An actual system built according to a system definition; identity, configuration, version and conformance are separately described.
- **CON-059 — Non-component thing:** A thing not modeled as a component in the given context, including data and assets; not necessarily an absolute leaf.
- **CON-060 — Edit/manage mode:** Intended mode for inspecting presented things and performing authorized, supported edits or substitutions; selection does not confer permission.
- **CON-061 — Interaction profile:** Identified versioned selection of applicable input, display, presentation and controller definitions/preferences; not a System Definition, authority grant or firmware image.
- **CON-062 — Profile resolution:** Determine effective compatible settings/bindings from applicable profile scopes; candidate precedence and locks are not yet a production algorithm.
- **CON-063 — Profile activation:** Commit or reject a validated effective configuration for a scope; separate saved revision, active state, preview and recovery.
- **CON-064 — Acquisition receipt:** Scoped account of actual capture/stop/storage/publication results; a request, success display or input release alone is not proof of a durable record.

## Purpose and boundaries

- **CON-065 — Purpose:** The intended change or benefit that gives a system a reason to exist.
- **CON-066 — Stakeholder:** A person or group affected by a decision, behavior, or outcome.
- **CON-067 — User need:** A condition or outcome a stakeholder needs within a particular situation.
- **CON-068 — Scope:** The explicit boundary of what a model, project, or release addresses.
- **CON-069 — Assumption:** A premise accepted provisionally until supported, changed, or rejected.
- **CON-070 — Outcome:** A change in the world or user experience that can be evaluated.
- **CON-071 — System of systems:** Multiple independently bounded systems interacting through relationships and shared conditions.
- **CON-072 — Operating model:** A conceptual arrangement of responsibilities and capabilities; it need not imply a kernel.

## Identity and context

- **CON-073 — Thing:** An identifiable subject of modeling that can participate in relationships.
- **CON-074 — Identifier:** A representation used to refer to an identity within a namespace or scope.
- **CON-075 — Namespace:** A context within which identifiers are interpreted and managed.
- **CON-076 — Context world:** A modeled scope in which contextual subjects and associations are interpreted.
- **CON-077 — Juncture:** A situated point of interaction, transition, or association among contexts.
- **CON-078 — Anchor:** The source-side endpoint or role of a directed association in this data model.
- **CON-079 — Target:** The destination-side endpoint or role of a directed association in this data model.
- **CON-080 — Association:** A meaning-bearing connection among subjects, potentially qualified by context and time.
- **CON-081 — Link:** A navigable or structural connection; its existence alone does not establish a richer association.
- **CON-082 — Alias:** An additional name or identifier for a subject whose equivalence needs evidence.

## Models and definitions

- **CON-083 — Concept:** An abstract unit of meaning used to describe a subject or capability.
- **CON-084 — Domain:** An area of meaning or responsibility with its own concepts and rules.
- **CON-085 — Model:** A purposeful representation that selects and organizes aspects of a subject.
- **CON-086 — Concept template:** A proposed reusable basis for deriving models; its exact identity and mapping remain open.
- **CON-087 — Schema:** A formal description of permitted data structures or representations.
- **CON-088 — Invariant:** A condition intended to hold across the states or transitions within its stated scope.
- **CON-089 — Instance:** A particular realization or occurrence interpreted with respect to a definition.
- **CON-090 — Representation:** A form in which meaning or state is expressed for storage, exchange, or use.
- **CON-091 — Mapping:** An explicit correspondence between meanings or representations in different models.
- **CON-092 — Conformance:** The assessed relationship between an artifact or behavior and specified requirements.
- **CON-093 — Semantic drift:** A change in meaning that can occur while a label, interface, or representation persists.
- **CON-094 — Model evolution:** The controlled change of definitions and their compatibility over time.

## Domain cores and engines

- **CON-095 — Domain core:** A configured grouping of foundational concepts and responsibilities for an area of meaning.
- **CON-096 — Operational engine:** A component or arrangement that performs a class of operations under defined conditions.
- **CON-097 — Operation:** An action with inputs, effects, outcomes, and failure conditions.
- **CON-098 — Consumer:** An entity or subsystem that requests or uses a capability.
- **CON-099 — Workflow:** A coordinated sequence or graph of activities and decisions.
- **CON-100 — Orchestration:** The coordination of operations across participants, dependencies, and failure states.
- **CON-101 — Automation:** Execution of selected activities with less direct human intervention under stated authority.
- **CON-102 — Capability discovery:** Finding what a provider can actually offer in the current context.

## Composition and configuration

- **CON-103 — Composition:** The arrangement of constituents and their relationships into a larger subject.
- **CON-104 — Parameter:** A named value or choice that influences a model or realization.
- **CON-105 — Binding:** An association that connects a requirement or interface to a selected value or provider.
- **CON-106 — Extension point:** A defined place where additional behavior or content may be attached.
- **CON-107 — Substitution:** Replacing one constituent or provider while addressing relevant compatibility and authority.
- **CON-108 — Compatibility:** Fitness of subjects to work together under specified assumptions and versions.
- **CON-109 — Mix:** A source-specific composition operation whose identity effects must be defined in its own contract.
- **CON-110 — Merge:** A source-specific combination operation whose identity and conflict effects must be defined explicitly.
- **CON-111 — Variant:** A differentiated configuration or derived form sharing some specified basis.
- **CON-112 — Reuse:** Applying a definition, component, or capability in more than one context.
- **CON-113 — Derivation:** A documented relationship in which one artifact or model is developed from another.
- **CON-114 — Feature selection:** Choosing which optional capabilities or variants apply to a particular realization.
- **CON-115 — Dependency resolution:** Determining compatible prerequisites and bindings for selected constituents.

## Products, surfaces and hosts

- **CON-116 — Product:** A bounded offering assembled to deliver intended outcomes to an audience.
- **CON-117 — Platform:** A set of shared capabilities and contracts supporting other realizations.
- **CON-118 — Realization:** A concrete arrangement that instantiates or implements selected models and choices.
- **CON-119 — Surface:** A context through which a system is used, observed, or produces effects.
- **CON-120 — Device:** A physical unit with particular resources, inputs, outputs, and constraints.
- **CON-121 — Host:** An existing environment that supplies and constrains services available to a hosted realization.
- **CON-122 — Target profile:** A stated combination of target conditions, capabilities, constraints, and acceptance criteria.
- **CON-123 — Native environment:** A realization that controls its own bounded operating environment to the extent actually supported.
- **CON-124 — Hosted environment:** A realization operating within the authority and limits of an existing host.
- **CON-125 — Browser surface:** A realization accessed through a browser and subject to its capabilities and restrictions.
- **CON-126 — Mobile surface:** A realization on a mobile host with device and operating-system constraints.
- **CON-127 — Desktop surface:** A realization on a desktop host with host-specific integration constraints.
- **CON-128 — Embedded surface:** A realization on a resource-constrained device with target-specific firmware constraints.
- **CON-129 — Responsive profile:** A defined viewport and interaction scenario used to evaluate adaptive presentation.
- **CON-130 — Effect:** A change produced by an operation in data, experience, a device, or an external environment.

## Interaction and accessibility

- **CON-131 — Interaction:** An exchange between a participant and a system in context.
- **CON-132 — User journey:** A sequence of user-intended steps and outcomes across one or more surfaces.
- **CON-133 — View:** A selected presentation or projection of information, not necessarily the underlying truth.
- **CON-134 — Navigation:** Movement among contexts, views, and available actions.
- **CON-135 — Input:** Information or commands received through a supported interaction channel.
- **CON-136 — Output:** Information or feedback presented or emitted through a supported channel.
- **CON-137 — Accessibility:** Design and verification of usable experiences for people with varied abilities and technologies.
- **CON-138 — Adaptation:** Changing presentation or interaction in response to context and supported capabilities.
- **CON-139 — Inspection:** Examining a subject, its state, relationships, or available actions.
- **CON-140 — Editing:** Changing a subject under applicable authority and validation.
- **CON-141 — Notification:** A communicated event or condition intended to inform a participant.
- **CON-142 — Attention:** The limited capacity a system should respect when presenting information or requests.
- **CON-143 — Spatial view:** A visual arrangement that projects relationships into two or three dimensions.
- **CON-144 — Feedback:** Information about an operation's progress, outcome, or failure.
- **CON-145 — Critical alert:** A high-importance condition whose delivery and accessible recovery need explicit design.

## Data, storage and exchange

- **CON-146 — Data:** A representation of information used or managed by a system.
- **CON-147 — Data shape:** The structure and meaning of a representation within a defined context.
- **CON-148 — Storage:** A managed place or mechanism for retaining data for some period.
- **CON-149 — Internal storage:** Storage integrated with a target, subject to its actual hardware and host constraints.
- **CON-150 — Removable storage:** Storage media that can be inserted, removed, or transferred and can fail independently.
- **CON-151 — File:** A named data object in a storage environment with host-specific semantics.
- **CON-152 — Import:** Bringing external data into a target context with validation and mapping.
- **CON-153 — Export:** Producing a representation for use or retention outside its originating context.
- **CON-154 — Backup:** A separately retained copy intended to support recovery under specified conditions.
- **CON-155 — Restore:** Recovering selected data or state from a known usable backup or equivalent source.
- **CON-156 — Migration:** Moving or transforming data or state between versions, systems, or contexts.
- **CON-157 — Portability:** The ability to move or use data or capabilities across stated boundaries.
- **CON-158 — Integrity:** The degree to which data remains complete and unaltered as required by a defined expectation.
- **CON-159 — Conflict:** Competing changes, claims, or requirements that cannot all be applied without a resolution.
- **CON-160 — Retention:** Rules and practices for keeping or disposing of data over time.
- **CON-161 — Synchronization:** Coordinating state across locations or participants under explicit conflict rules.

## Authority, trust and privacy

- **CON-162 — Authority:** A scoped basis for a subject to perform or delegate specified actions.
- **CON-163 — Authorization:** The evaluation of whether an action is allowed in a particular context.
- **CON-164 — Authentication:** Establishing confidence in a claimed identity for a specified purpose.
- **CON-165 — Credential:** A presented or held artifact used in an identity or authority process.
- **CON-166 — Delegation:** A controlled grant of some authority from one principal to another.
- **CON-167 — Revocation:** Ending or limiting previously granted authority under defined conditions.
- **CON-168 — Privacy:** Appropriate control and handling of information about people and their contexts.
- **CON-169 — Sensitivity:** A contextual characterization of the consequences of exposure or misuse.
- **CON-170 — Trust boundary:** A boundary across which assumptions about identity, authority, or data handling change.
- **CON-171 — Audit:** A reviewable record or process for examining actions and decisions.
- **CON-172 — Least authority:** A design principle of granting only authority needed for a stated purpose.
- **CON-173 — Disclosure:** Making information available to another party or context under applicable rules.

## Operation and recovery

- **CON-174 — Startup:** The process of bringing a realization into an operational state.
- **CON-175 — Shutdown:** A controlled transition out of operation with stated persistence behavior.
- **CON-176 — Installation:** Introducing a compatible artifact into an environment through a validated process.
- **CON-177 — Package:** A distributable collection with defined metadata, contents, and installation rules.
- **CON-178 — Firmware:** Software associated with device-level operation whose installation depends on target support.
- **CON-179 — Update:** Changing an installed artifact or system state through a managed transition.
- **CON-180 — Transition:** A movement from one state or realization to another under specified conditions.
- **CON-181 — Safe mode:** A reduced operating state intended to support diagnosis or recovery when implemented.
- **CON-182 — Recovery:** Restoring an acceptable operating or data state after a failure or interruption.
- **CON-183 — Rollback:** Returning to a previously captured or known state within a defined scope and limits.
- **CON-184 — Undo:** Reversing a supported prior operation where its effects can be reversed or compensated.
- **CON-185 — Compensation:** A further operation that mitigates an earlier effect when literal reversal is unavailable.
- **CON-186 — Failure:** A condition in which behavior does not meet its defined expectation.
- **CON-187 — Diagnostics:** Observations and procedures used to identify operational conditions and faults.
- **CON-188 — Health:** An evaluated operational condition against stated criteria.
- **CON-189 — Availability:** The ability of a capability to be used under stated conditions and timeframes.
- **CON-190 — Offline operation:** Behavior under absent or limited network connectivity, defined per journey.
- **CON-191 — Resource limit:** A specified bound on a resource or operation for a particular target.

## Decisions, evidence and stewardship

- **CON-192 — Decision:** A recorded choice among alternatives under a stated authority and context.
- **CON-193 — Alternative:** A candidate option that could satisfy some or all of a decision's needs.
- **CON-194 — Tradeoff:** A comparison in which improving one consideration may worsen another.
- **CON-195 — Decision record:** A durable account of a decision, alternatives, reasons, status, and consequences.
- **CON-196 — Requirement:** A stated condition or outcome to be satisfied and assessed.
- **CON-197 — Acceptance criterion:** An observable condition used to decide whether a scoped requirement is met.
- **CON-198 — Claim:** A statement whose authority, scope, support, and status can be evaluated.
- **CON-199 — Verification:** Checking whether specified conditions or requirements are met within a stated scope.
- **CON-200 — Validation:** Assessing whether a solution is fit for an intended use in its real context.
- **CON-201 — Scenario:** A concrete set of conditions and actions used to explore or assess behavior.
- **CON-202 — Test:** A defined procedure and observation used to evaluate a scoped expectation.
- **CON-203 — Uncertainty:** A material unknown or unresolved variation affecting understanding or decisions.
- **CON-204 — Owner direction:** An expressed product or project direction attributable to the responsible owner.
- **CON-205 — Proposal:** A candidate idea or specification that has not necessarily been adopted.
- **CON-206 — Implementation:** An actual constructed realization, distinguished from documents that describe it.
- **CON-207 — Observed behavior:** An outcome directly recorded in a specified environment and test.
- **CON-208 — Authority scope:** The subjects and decisions for which a source or person has standing.
- **CON-209 — Freshness:** The relevance of information to a specific time, revision, and subject.
- **CON-210 — Review:** A structured examination of an artifact or decision by appropriate participants.

## Graph and knowledge navigation

- **CON-211 — Node:** A graph record representing a concept, assertion, source, or other explicitly typed subject.
- **CON-212 — Edge:** A record expressing a directed relationship between identified endpoints.
- **CON-213 — Predicate:** The named relationship type that determines how an edge should be interpreted.
- **CON-214 — Role:** The function an endpoint has within a particular relationship.
- **CON-215 — Qualifier:** Additional scope or conditions that affect interpretation of an assertion.
- **CON-216 — Graph context:** A defined interpretive frame for graph records or traversal.
- **CON-217 — Assertion:** A traceable statement that may be supported, disputed, or scoped.
- **CON-218 — Source anchor:** A locator for the part of a source used to support an assertion.
- **CON-219 — Neighborhood:** A selected set of nearby or semantically related nodes relative to a starting point.
- **CON-220 — Traversal:** A rule-guided exploration of graph relationships from selected starting nodes.
- **CON-221 — Projection:** A chosen view of a graph that omits or transforms some information for a purpose.
- **CON-222 — Facet:** A navigational dimension used to filter or compare subjects.
- **CON-223 — Hierarchy:** A selected parent-child organization that may coexist with nonhierarchical relations.
- **CON-224 — Cycle:** A path that returns to an earlier node and must be handled safely by traversal.
- **CON-225 — Hyperedge:** A relationship involving more than two participants, representable as a qualified assertion node.
- **CON-226 — Graph index:** A derived lookup structure that accelerates graph discovery without becoming the source of truth.

## Planning and sustainability

- **CON-227 — Milestone:** A meaningful checkpoint with scoped conditions for completion.
- **CON-228 — Release:** A versioned collection of capabilities and evidence made available to an audience.
- **CON-229 — Roadmap:** A revisable sequence of intended work and dependencies.
- **CON-230 — Readiness gate:** A decision point with explicit evidence and authority for proceeding.
- **CON-231 — Maintenance:** Ongoing work to preserve, repair, adapt, or improve a realization.
- **CON-232 — Support:** Assistance and processes for users and operators when questions or failures arise.
- **CON-233 — Governance:** Allocation of decision rights, accountability, and review processes.
- **CON-234 — Stewardship:** Care for the quality, continuity, and responsible evolution of a subject.
- **CON-235 — Inventory:** A scoped record of assets, definitions, states, or other subjects.
- **CON-236 — Deprecation:** A communicated transition away from a capability with defined expectations.
- **CON-237 — Retirement:** Ending support or operation under an explicit transition and data policy.
- **CON-238 — Cost:** A resource or consequence incurred across creation, operation, or change.
- **CON-239 — Ecosystem:** A collection of interacting participants, products, environments, and relationships.
- **CON-240 — Interoperability:** The ability of systems to exchange and use information or capabilities under agreed conditions.
- **CON-241 — Resilience:** The ability to sustain or regain acceptable outcomes under disturbances.
- **CON-242 — Observability:** The capacity to understand relevant internal conditions from available signals.

## Relationship predicates

- **CON-243 — organizes:** An editorial grouping helps navigate a subject; it does not imply ownership.
- **CON-244 — can have:** A subject may possess or be described using another subject in a scoped model.
- **CON-245 — can refer to:** A representation can point to a subject; resolution and authority remain separate.
- **CON-246 — can relate:** A relationship may connect a subject in a specified role and context.
- **CON-247 — can describe:** A subject may describe another subject without being identical to it.
- **CON-248 — can constrain:** A subject may limit another under specified conditions.
- **CON-249 — can provide:** A provider or arrangement may make a capability available under a contract.
- **CON-250 — can use:** A subject may use another subject where compatibility and authority permit.
- **CON-251 — can compose:** A subject may combine or contain other subjects under a defined composition model.
- **CON-252 — can realize:** A concrete arrangement may implement or instantiate a model or offering.
- **CON-253 — can inform:** A subject can contribute information to another without establishing its truth.
- **CON-254 — can require:** A selected subject can require another when its explicit conditions apply.
- **CON-255 — can evaluate:** A subject may assess another against stated criteria and evidence.
- **CON-256 — can produce:** An operation or subject may generate a stated output or effect.
- **CON-257 — can change:** An operation can change a subject under stated conditions.
- **CON-258 — distinguish from:** Subjects are meaningfully distinct; their relations do not establish equivalence.
- **CON-259 — can support:** A subject may assist another when the stated conditions hold.
- **CON-260 — can scope:** A subject may specify the context, reach, or applicability of another.
- **CON-261 — can precede:** A lifecycle activity can occur before another in a chosen workflow, not necessarily universally.

