# Subject catalog directory

This is a subject inventory for a general Tab5 development foundation, complete for the initial capture scope. It maps useful technical, conceptual and practical starting points without prescribing a particular architecture or requiring any implementation. Each record has a stable label and a short note. The same topic can occur in different views: for example a hardware component, its proposed parameters, and a provider operation. These are distinct typed records, not a claim of 2,143 unique physical parts or completely independent features.

| Subject catalog | Labeled records |
| --- | ---: |
| [Cross-domain responsibilities](../docs/INVENTORY.md) | 158 |
| [Selected Bluetooth switch investigations](../docs/BLUETOOTH_SWITCH.md) | 12 |
| [Hardware components and diagnostic targets](HARDWARE_COMPONENTS.md) | 155 |
| [Pin and signal research](HARDWARE_INTERFACES.md) | 52 |
| [Candidate hardware parameters](HARDWARE_PARAMETERS.md) | 609 |
| [Variant, identification and provider questions](HARDWARE_VALIDATION.md) | 42 |
| [Libraries, tools and platform resources](TECHNOLOGIES.md) | 27 |
| [Development and ecosystem resources](RESOURCES.md) | 80 |
| [Concept and relationship vocabulary](CONCEPTS.md) | 261 |
| [Model and contract investigation labels](MODEL_CHECKS.md) | 48 |
| [Interaction and presentation options](INTERACTION_PROFILES.md) | 120 |
| [Practical implementation building blocks](IMPLEMENTATION_PATTERNS.md) | 119 |
| [Experience and platform patterns](EXPERIENCE_PATTERNS.md) | 90 |
| [Application and service ideas](APPLICATIONS.md) | 370 |
| **Total** | **2,143** |

[Machine-readable label and note table](LABELS.tsv) is a navigation export of the labeled Markdown entries; the catalog pages own the individual notes. IDs have no implication for execution, schema identity, access rights, or hardware support. The numbers are record counts, not measures of completed implementation. Search by label, domain, or ID and choose a useful subset for a project.

## Qualify every item

Read the [developer guide](../docs/DEVELOPER_GUIDE.md) for evidence distinctions. In particular, hardware research and pin candidates require exact board identification, diagnostic fields require actual driver support, application ideas may require external hardware or software, and design patterns remain optional. The [platform profile](../docs/HARDWARE.md) and [input service](../docs/INPUT.md) record the shipped scope and evidence separately.

Enrich individual entries when relevant; synthesize independently useful engineering guides as knowledge becomes actionable. Extend the inventory when useful new subjects emerge; physical validation belongs to later engineering work.

## Additional navigation and maintenance

- [Master inventory](../INVENTORY.md): aggregate coverage and evidence boundaries.
- [Stable label lookup index](INDEX.md): all identifier prefixes and owning catalogs.
- [Inventory data contract](SCHEMA.md): canonical note format, TSV fields and update checks.
- [Knowledge maintenance](../docs/KNOWLEDGE.md): individual enrichment and verification method.
