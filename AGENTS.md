# Working with Control

Read [MASTER_BOOT_PROMPT.md](MASTER_BOOT_PROMPT.md), [STATUS.md](STATUS.md) and [INDEX.md] before substantive work. Use the existing services and pinned build as a foundation; preserve useful separations and user changes. Follow the [integration guide](docs/INTEGRATION.md), [build procedure](docs/BUILD.md), [validation](docs/VALIDATION.md) and [inventory schema](inventory/SCHEMA.md) as applicable.

- Scope hardware claims to exact revision, configuration and evidence. Do not treat catalog candidates or compilation as verified physical features.
- Do not log typed content, passkeys, keys, peer credentials or secrets. Separate trust, connectivity, readiness, selection and delivery.
- Maintain single ownership of shared resources and safe boot, memory and recovery behavior. Do not flash, erase, provision or operate hardware without task-specific authorization.
- Keep one coherent source tree and one current release set. Only publish firmware after tests, target build, artifact layout and hash checks. Reconcile status, release manifest and source together.
- For substantive work document scope, decision, evidence, validation, limits and next action; favor current engineering guides over chronological logs. Preserve stable catalog IDs and synchronize the TSV.

For context switching and repository orientation, read [grid/README.md](grid/README.md) and [grid/manifest.json](grid/manifest.json). Follow local authority and current revision first; do not treat the grid as a grant. Record gaps or proposed updates at handoff.
