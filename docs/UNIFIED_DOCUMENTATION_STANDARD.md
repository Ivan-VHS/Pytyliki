# Unified Documentation and Semantics Standard

**Canonical specification:** [Ivan-VHS Unified Documentation and Semantics Standard v1.2](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md).

This file is Pytyliki's local entry point to the shared policy, not a second organization-wide copy. The DAK document is the only cross-repository normative source for terminology, maturity, runtime state, verification, evidence, compression, monolithization and unification.

## Pytyliki application

- **Compression:** remove repeated explanations while preserving exact processor facts, ISA distinctions, C11 ABI layouts, report fields, units, workload bounds, diagnostics and measurement provenance.
- **Monolithization:** keep one owner for architecture, capability status, ABI, report schema, benchmark methodology, CLI/workbench behavior and embedded-device simulation boundaries. Topic modules remain separate when their contracts differ.
- **Unification:** use the same names and status vocabulary in source, headers, schemas, tests, README and docs. Distinguish host inspection from simulation, measured output from recommendation, CLI from desktop, and implemented behavior from proposals.

The source, build configuration, versioned contracts, tests and CI evidence remain authoritative for implementation claims. Read [Documentation Control](DOCUMENTATION_CONTROL.md) for Pytyliki-specific publication gates and [Documentation Compression and Integrity Standard](DOCUMENTATION_COMPRESSION_STANDARD.md) for the lossless editing workflow.
