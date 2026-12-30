# Pytyliki documentation

The root [README](../README.md) is the product entry point: purpose, supported capabilities, implementation maturity, quick build and safety boundaries. The [workstation UI screenshot](../assets/screenshots/pytyliki-workstation.png) shows the host application; it is not evidence of kernel privileges or device mutation.


- [Memory Insights](MEMORY_INSIGHTS.md) — read-only host CPU, RAM, swap, load and pressure analysis.
- [File Integrity and integrated Workbench capabilities](WORKBENCH_CAPABILITIES_V1.md) — eight functional application surfaces and 96 new stable capability IDs.
- [Machine-readable Workbench capability catalogue](../catalogs/workbench-capabilities.v1.json) — implementation maturity, canonical owner and effect policy for each capability.

## Start here

- [First steps](ONBOARDING.md) — configure a clean build, run the CLI and interpret a local diagnostic session.
- [Feature matrix](FEATURES.md) — delivered behavior, partial surfaces and explicit non-goals.
- [Architecture](ARCHITECTURE.md) — module ownership, data flow and dependency boundaries.
- [Security and trust boundaries](SECURITY_AND_TRUST_BOUNDARIES.md) — read-only operation, untrusted input and resource limits.

## Native interface and contracts

- [Pytyliki Spec v1.0](SPEC-PYTYLIKI-v1.0.md) — target, ABI, layout, address-domain and memory rules.
- [KREMNIY v1](KREMNIY-v1.md) — low-level hardware profile and maturity boundary.
- [Report envelope](REPORT_ENVELOPE.md) — versioned JSON report and evidence metadata.
- [Diagnostics C ABI v1](DIAGNOSTICS_C_ABI_V1.md) — caller-owned buffers and ABI constraints.
- [Memory arena](MEMORY_ARENA.md) — bounded allocation primitives.
- [QCS native inspection](QCS_NATIVE.md) — static source diagnostics; inspected code is not executed.
- [Mathematical specifications](../math/README.md) — numeric and measurement contracts.

## Measurement and evidence

- [TRACE ledger v1](PYTYLIKI_TRACE_LEDGER_V1.md) — bounded in-memory measurement history; no automatic polling or file persistence.
- [Benchmark statistics](BENCHMARK_STATISTICS.md) — methodology, compatibility and provenance.
- [Engineering gates](ENGINEERING.md) — CMake/CTest, sanitizers and acceptance requirements.
- [RFC template](RFC_TEMPLATE.md) — review requirements for language, ABI, target and hardware-contract changes.

## Architecture governance

- [Engineering governance](ENGINEERING_GOVERNANCE_V1.md) — source of truth, build ownership and file policy.
- [Architectural restructuring](ARCHITECTURAL_RESTRUCTURING_PROGRAM_V1.md) — component boundaries, dependency direction and migration gates.
- [Architecture Decision Records](adr/README.md) — durable native-ownership and ABI decisions.
- [Reaper integration](REAPER_INTEGRATION.md) — pinned policy integration and current boundaries.
- [Reaper/Pytyliki native target](REAPER_PYTYLIKI_ONLY_TARGET.md) — provider ownership and migration requirements.

## Browse by topic

- [Architecture and contracts](clusters/architecture.md)
- [Processor and computational labs](clusters/processor-labs.md)
- [Quality and evidence](clusters/quality-evidence.md)
- [UI and visual system](clusters/ui-visual.md)
- [Integrations and federation](clusters/federation.md)
- [Planning and governance](clusters/governance-planning.md)

## Documentation rule

- [Documentation standard](UNIFIED_DOCUMENTATION_STANDARD.md)
- [Engineering evolution framework](ENGINEERING_EVOLUTION_FRAMEWORK.md)
- [Repository evolution directives](REPOSITORY_EVOLUTION_DIRECTIVES.md)

## Evidence and maturity

Describe behavior from source, build configuration, schemas, tests and CI evidence. Processor discovery is read-only; benchmark values are local measurements. Embedded register and memory models use a fake/test backend unless a separately qualified physical implementation is explicitly present. The native C ABI is opt-in and requires an explicitly selected trusted library.

**The index is navigation, not proof of implementation.** Mark partial, simulated and planned capabilities accordingly.

## Repository structure

- [Repository structure profile](REPOSITORY_STRUCTURE_PROFILE.md) — maps the shared standard to the C11/CMake source, ABI, fixtures and CTest layout.
- [Five development directions — Pytyliki adaptation](FIVE_DIRECTIONS_ADAPTED.md) — processor workstation, read-only device evidence, native ABI, platform diagnostics and hardware boundaries.
- [Reaper Flow Contract v1](FLOW_CONTRACT_V1.md) — bounded native validation of typed flow plans, ownership, effects and resource budgets.

- [Iron Syntax v2](IRON_SYNTAX_V2.md) — plain lower-case word records without decorative punctuation.
- [system_array syntax v2](SYSTEM_ARRAY_SYNTAX.md) — one canonical mobile-friendly directive spelling.

- [QCS source syntax v2](QCS_SOURCE_SYNTAX_V2.md) — ASCII keyword frames, simple attributes and mobile-friendly examples.

## Human continuity research

- [HC-CRG Facility Telemetry Contract v1](HC_CRG_FACILITY_TELEMETRY_V1.md) — bounded local-only read-only facility measurements; no actuator, clinical or cryogenic control path.
