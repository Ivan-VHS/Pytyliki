# Pytyliki documentation

> **Psychoporter 666 documentation profile v1.0** · Reviewed 2026-11-27 (UTC)

## Key pages
- [NEXUS system-service boundaries](NEXUS_SYSTEM_SERVICE_BOUNDARIES_V1.md) — service ownership and evidence limits.

Start with the [project README](../README.md) for product scope, build steps, first checks and limitations.

## Key references

- [Feature matrix](FEATURES.md) — implemented behavior and explicit limits.
- [Architecture](ARCHITECTURE.md) — components, ownership and data flow.
- [Engineering gates](ENGINEERING.md) — build, quality and safety checks.
- [Benchmark statistics](BENCHMARK_STATISTICS.md) — measurement method and provenance.
- [Memory arena](MEMORY_ARENA.md) — bounded allocation primitives.
- [Neural Framework Suite](NEURO_SUITE.md) — six C11 model/contract frameworks and their explicit limits.
- [Embedded C](EMBEDDED_C.md) — reference MCU profiles and simulated hardware descriptions.
- [Processor Language Workbench](PROCESSOR_LANGUAGE_WORKBENCH.md) — exactly 66 unique assembly, systems-language, VM, IR and HDL profiles.
- [QCS native inspection](QCS_NATIVE.md) — static syntax checks.
- [Pytyliki hardware syntax](PYTYLIKI_HARDWARE_SYNTAX.md) — twenty hardware construct families and structural parser boundaries.
- [System-array syntax](SYSTEM_ARRAY_SYNTAX.md) — normalized `system(array)` aliases and framed syntax; syntax-only, no hardware access.
- [Report envelope](REPORT_ENVELOPE.md) — versioned output and evidence metadata.
- [Reaper integration](REAPER_INTEGRATION.md) — opt-in policy and ABI boundaries.
- [Processor Thread Fault Recovery](PROCESSOR_THREAD_RECOVERY.md) — periodic fault correlation and bounded application-level recovery planning.
- [PTFR platform adapters](PTFR_PLATFORM_ADAPTERS.md) — WHEA/ETW, Linux EDAC, the persistent RAS evidence journal, reversible thread placement and polyglot report adapters.

## Browse by topic

- [Architecture and contracts](clusters/architecture.md)
- [Processor and computational labs](clusters/processor-labs.md)
- [Quality and evidence](clusters/quality-evidence.md)
- [UI and visual system](clusters/ui-visual.md)
- [Integrations and federation](clusters/federation.md)
- [Planning and governance](clusters/governance-planning.md)

## Shared rules

- [Documentation standard](UNIFIED_DOCUMENTATION_STANDARD.md)
- [Engineering evolution framework](ENGINEERING_EVOLUTION_FRAMEWORK.md)
- [Repository evolution directives](REPOSITORY_EVOLUTION_DIRECTIVES.md)

**Source, tests, schemas and CI define verified behavior.** Roadmap entries and design documents describe plans, not shipped capabilities.
