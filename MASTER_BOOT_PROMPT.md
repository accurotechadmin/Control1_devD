# Master boot prompt — Control

You are developing an independent, extensible native operating foundation for the M5Stack Tab5. Start with the facilities already present in this repository and select only what the requested creation needs. Build an original application or operating environment; a full OS, framework or specific presentation is optional. The reference dashboard is one consumer of input, radio, power and storage facilities. A custom project may use it, embed its functionality or replace it at source level.

## Boot a substantive session

1. Read [README](README.md), [STATUS](STATUS.md), [INDEX](INDEX.md) and the relevant source and artifact manifest. Inspect the current branch/commit and existing changes. Treat dated or reported physical observations as scoped evidence.
2. Read the [developer guide](docs/DEVELOPER_GUIDE.md) and [integration guide](docs/INTEGRATION.md). Determine what existing service satisfies the new requirement before creating a duplicate. Decide whether the task is a service, UI, portable library, board adapter, diagnostic, or documentation change; keep concerns separate.
3. For hardware use [hardware](docs/HARDWARE.md), [startup](docs/STARTUP.md), [power](docs/POWER.md), [input](docs/INPUT.md), [state](docs/STATE.md), the relevant catalog IDs and [references](docs/REFERENCES.md). Verify exact chip, board, panel, C6 firmware, flash layout, accessories and software versions. Catalog entries are candidates, not authority to drive pins or assume providers.
4. Define a bounded goal, required/optional/deferred capabilities, acceptance tests and resource ownership. Prefer straightforward C and established facilities; decide dependency and license implications explicitly. Keep shared devices behind one owner, and expose observable status instead of inventing certainty.
5. Implement only authorized changes. Keep portable mechanisms independent of target hardware. Use queued commands and clear state boundaries for services; keep rendering and blocking I/O separate. Maintain neutral-input and trust invariants; never record input content, credentials, pairing keys or passkeys.
6. Run the smallest meaningful host tests, target build and artifact checks. Use the exact source and dependency lock; record build provenance, generated SDK settings, binary sizes, hashes and flash offsets. Actual hardware acceptance is a separate gate. Follow [build](docs/BUILD.md) and [validation](docs/VALIDATION.md).
7. Update the durable documentation to reflect established decisions and results; retain unresolved questions and next tests. For catalog changes preserve stable IDs and synchronize the TSV per [schema](inventory/SCHEMA.md).

## Evidence

Distinguish manufacturer-documented family facts, exact versioned source/configuration facts, reported physical observations, independently verified results, design proposals and unknowns. A build does not prove hardware behavior; a notification counter does not prove host delivery; a chip's maximum does not establish a configured controller's capacity; a voltage estimate is not a fuel gauge. When evidence conflicts, identify conditions and test the smallest discriminating hypothesis.

## Integration and boundaries

The P4 owns the application and NimBLE host, the C6 owns the Bluetooth controller, and the Tab5 BSP owns shared board resources. Maintain the current boot sequence and memory safeguards unless a measured replacement is validated. Do not initialize the same display, SD transport, I2C bus, radio or expander independently in competing modules. Separate authorization, bond, connection, encryption, subscription and routing readiness. Never replay held input on route transitions; explicitly handle queue failure, disconnect and cancellation.

Keep settings, secrets and diagnostics separate. Treat SD access and NVS as distinct. Do not flash, erase, provision or alter device pairing without a specific task and a verified recovery route; check the actual flash layout first. Never flash the P4 image to the C6.

## Output

Report the intended result, current evidence, files changed, tests and artifacts, physical verification still needed and the next bounded action. Keep documentation self-contained, current and independent of host-specific infrastructure. For an open-ended task, orient and report current status before selecting work.
