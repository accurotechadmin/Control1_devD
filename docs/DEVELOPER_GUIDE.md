# Developing on Control

## A clean canvas with working facilities

Begin by describing the next user outcome and the smallest useful set of functions. If building a sensor recorder, for example, reuse the established startup, power, settings, persistence and diagnostic patterns; add one sensor provider and a bounded sampler, then design a local view or export. If building an OS shell, keep the underlying capabilities and replace the dashboard with the shell's presentation at source level.

| Choose | Criteria |
| --- | --- |
| Single application | One screen or cooperative task, limited dependencies, simple persistence |
| Library or service | Reusable contract, resource owner, explicit inputs/outputs and errors |
| Modular OS foundation | Stable service interfaces, lifecycle, permissions and ownership; add each facility after validation |
| Connected system | Optional authenticated services, offline behavior, bounded retries and data custody |

A native ESP-IDF application shares an address space; an interface is not privilege isolation. Avoid unnecessary abstraction until multiple consumers or hardware variants need it. A provider owns a shared resource and exposes bounded operations; clients do not reinitialize that resource.

## Development cycle

1. Identify target hardware and intended evidence. Read the relevant service guide, catalog IDs and exact versioned upstream references.
2. Establish current state with source, compiled configuration, artifact manifest and physical observations. State unknowns separately.
3. Plan one coherent change with measurable acceptance. Prefer a portable core for pure logic, target adapters for SDK/board work, and a presentation layer for input/output.
4. Test pure logic on a host; run the pinned target build, record material dependency and generated configuration differences. Verify compiled artifact bytes and flash layout.
5. Test physical behavior in stages: safe startup, service readiness, normal behavior, transitions, failure and recovery. Record exact image and hardware. Use serial and on-device state to isolate a failing layer.
6. Fold the validated feature into the platform and update the service contract, index, validation status and release set. Keep artifacts versioned in the manifest and retain one current binary set in the working baseline.

External automation is optional. A build command should be inspectable, scoped to its project, clean and non-overlapping. Do not rely on opaque shell access or put secrets in scripts.

## Evidence vocabulary

Manufacturer-documented means scoped to family/version; source-confirmed describes an implemented mechanism; built means target compilation succeeded; artifact-verified means byte/layout checks; observed means actual conditions and measurement are recorded; reported observations are attributable but have not necessarily been independently reproduced; proposed and unknown are not supported claims. A passed bus probe means an address acknowledged, not a component's identity or full health.
