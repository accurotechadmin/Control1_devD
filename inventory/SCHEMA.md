# Inventory record data contract

## Canonical representation

Each atomic record is owned by exactly one Markdown catalog, in a structured list item:

```markdown
- **EXAMPLE-001 — Subject label:** A concise note, including any essential uncertainty.
```

This example is illustrative, not an allocated ID. IDs are persistent lookup keys, not code symbols, schema IDs, hardware addresses, priority levels, authorization or evidence of implementation. The heading containing a record supplies its domain/group context. A label may repeat in a different context; an ID may not be reused for a new meaning. The canonical record is the Markdown note, not the derived table.

## Machine-readable projection

[LABELS.tsv](LABELS.tsv) is UTF-8 tab-separated text with a header and five fields:

| Field | Meaning |
| --- | --- |
| `id` | Stable unique record identifier; preserve punctuation, case and leading zeros |
| `domain` | Heading/group in the owning catalog; contextual classification, not a type system |
| `label` | Concise subject label |
| `note` | Concise note text corresponding to the canonical entry |
| `document` | Repository-relative owning Markdown file path |

Each row has one ID and exactly five tab-separated fields. Use one logical line per row; literal tabs or newlines embedded in a field must be normalized for the projection while preserving meaning in Markdown. Do not treat numeric-looking IDs as numbers. Use the header, not positional guesses, when writing consumers. Ordering is for navigation and not execution or priority. Read the owning document to recover context and Markdown links/formatting.

## Baseline and edits

- Baseline: 2,143 distinct IDs in 14 catalogs; [catalog counts](README.md), [prefix index](INDEX.md) and [master inventory](../INVENTORY.md) describe coverage.
- Prefer retaining existing labels and notes for continuity. When evidence requires a correction, record why and preserve the useful original intent, update the projection and relevant references.
- New records use unique, coherent identifiers; check existing IDs first. A retired or overlapping ID remains traceable with its reason and successor/alias when applicable.
- Do not add rich descriptions to the TSV note column indiscriminately. The short note remains searchable; the rich entry is separately linked by its stable ID and a coverage ledger.
- Recalculate counts after changes, including the baseline-versus-new distinction. Never renumber existing labels simply to fill a gap or reorder records.

## Verification checklist

1. Parse the table as UTF-8 TSV; verify header, field count, nonempty ID/label/note/document and unique IDs.
2. Enumerate canonical **ID — label:** list entries from the 14 catalogs; compare the set of IDs, owning document and semantic note/label/domain with the TSV. Preserve Markdown’s intended meaning; whitespace normalization is not a license to change content.
3. Confirm every document path resolves, each ID occurs exactly once as a canonical entry, and all per-catalog and overall counts agree. Cross-references to an ID are allowed.
4. Check internal relative links, navigational coverage, evidence qualifiers and absence of secrets or private runtime data. For enrichment validate each ledger-to-rich-entry reference and actual entry quality separately.
5. When table generation or edits are automated, validate the output before publishing changes. The current baseline is documentation; this contract is not a claim that an automated validator is installed.

The [knowledge maintenance guide](../docs/KNOWLEDGE.md) defines enrichment-specific content and quality gates.
