# Stable label lookup index

Use the prefix to locate the canonical catalog for a record. Exact IDs and notes are in [LABELS.tsv](LABELS.tsv); the [catalog directory](README.md) groups subjects by document. Prefixes distinguish navigation families, not architectural layers, executable namespaces or hardware support.

| ID prefix | Records | Owning catalog |
| --- | ---: | --- |
| `SW-` | 12 | [BLUETOOTH_SWITCH.md](../docs/BLUETOOTH_SWITCH.md) |
| `HW-` | 155 | [HARDWARE_COMPONENTS.md](HARDWARE_COMPONENTS.md) |
| `PAR-` | 609 | [HARDWARE_PARAMETERS.md](HARDWARE_PARAMETERS.md) |
| `SIG-` | 52 | [HARDWARE_INTERFACES.md](HARDWARE_INTERFACES.md) |
| `VAR-` | 10 | [HARDWARE_VALIDATION.md](HARDWARE_VALIDATION.md) |
| `HQ-` | 14 | [HARDWARE_VALIDATION.md](HARDWARE_VALIDATION.md) |
| `API-` | 18 | [HARDWARE_VALIDATION.md](HARDWARE_VALIDATION.md) |
| `UX-` | 120 | [INTERACTION_PROFILES.md](INTERACTION_PROFILES.md) |
| `TECH-` | 27 | [TECHNOLOGIES.md](TECHNOLOGIES.md) |
| `CON-` | 261 | [CONCEPTS.md](CONCEPTS.md) |
| `APP-` | 370 | [APPLICATIONS.md](APPLICATIONS.md) |
| `EXP-` | 90 | [EXPERIENCE_PATTERNS.md](EXPERIENCE_PATTERNS.md) |
| `MOD-` | 10 | [MODEL_CHECKS.md](MODEL_CHECKS.md) |
| `FORM-` | 13 | [MODEL_CHECKS.md](MODEL_CHECKS.md) |
| `INV-` | 25 | [MODEL_CHECKS.md](MODEL_CHECKS.md) |
| `N-` | 138 | [INVENTORY.md](../docs/INVENTORY.md) |
| `CTL-` | 20 | [INVENTORY.md](../docs/INVENTORY.md) |
| `IMP-` | 119 | [IMPLEMENTATION_PATTERNS.md](IMPLEMENTATION_PATTERNS.md) |
| `RES-` | 80 | [RESOURCES.md](RESOURCES.md) |
| **Total** | **2,143** | **14 catalogs** |

Number suffixes are not globally consecutive or semantically ordered. Use exact IDs from the table rather than inventing a range from the count.

## Lookup and navigation

- Open [LABELS.tsv](LABELS.tsv), then search for an ID, label, note term or domain. The document column identifies the owning Markdown catalog.
- In a local checkout, use your editor's global search or these optional, read-only shell examples, from the repository root:

```sh
# Find an exact ID in the table (the first tab separates the ID).
awk -F '\t' '$1 == "SW-001"' inventory/LABELS.tsv
# Find HID-related notes, labels or domains.
grep -i 'HID' inventory/LABELS.tsv
# Count records, excluding the header.
awk 'END {print NR-1}' inventory/LABELS.tsv
```

- Open the owning catalog and find the bold ID at the beginning of its canonical list item. Related entries can provide additional views, but do not automatically grant a feature, imply support, or require a dependency.
- Follow [data contract](SCHEMA.md) for edits, [knowledge maintenance](../docs/KNOWLEDGE.md) for rich descriptions, and [master index](../INDEX.md) for non-catalog documents.
