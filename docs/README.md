# Pytyliki documentation


## 🧸 Kids’ Corner

**What is this?** This page is a map of Pytyliki’s manuals. It helps you find the right page without opening every file.

**How do I use it?** Pick the topic you need, open its link, and follow that page’s steps from top to bottom. Start with the project README for the big picture.

**Remember:** A list of features is not a promise that every planned feature is already ready. Check the status written on the page.

**Little dictionary:** index = a table of contents; feature = something the program can do; limit = something it cannot do.

> **Documentation review:** 2026-11-27 UTC · **CMake project:** 0.8.0 · **Core:** C11

## Key pages
- [NEXUS system-service boundaries](NEXUS_SYSTEM_SERVICE_BOUNDARIES_V1.md) — service ownership and evidence limits.

Start with the [project README](../README.md) for product scope, build steps, first checks and limitations.

## Key references

- [Feature matrix](FEATURES.md) — implemented behavior and explicit limits.
- [Architecture](ARCHITECTURE.md) — components, ownership and data flow.
- [Engineering gates](ENGINEERING.md) — build, quality and safety checks.
- [Benchmark statistics](BENCHMARK_STATISTICS.md) — measurement method and provenance.
- [Memory arena](MEMORY_ARENA.md) — bounded allocation primitives.
- [Audio genre-envelope analysis v1](AUDIO_GENRE_FINGERPRINT_V1.md) — read-only matching of spectral, crest and stereo envelopes.
- [Offline audio DSP analysis core v1](AUDIO_DSP_CORE_V1.md) — bounded read-only audio metrics and companion-library contract.
- [Reaper computation models backend v1](REAPER_COMPUTATION_MODELS_BACKEND_V1.md) — native C11 ownership, capability boundaries, fifteen-model crosswalk and integration-test maturity.
- [Embedded C](EMBEDDED_C.md) — reference MCU profiles and simulated hardware descriptions.
- [Virtual MCU programmer v1](EMBEDDED_VIRTUAL_PROGRAMMER_V1.md) — bounded C11 Flash model, protected regions, page writes and read-back verification.
- [100 low-level rules](PYTYLIKI_LOW_LEVEL_100_RULES.md) — implementation mapping, target contracts, maturity and verification boundaries.
- [QCS native inspection](QCS_NATIVE.md) — static syntax checks.
- [Pytyliki hardware syntax](PYTYLIKI_HARDWARE_SYNTAX.md) — twenty hardware construct families, structural parser and safety contracts.
- [MOS switch-level model v1](PHYSICAL_SWITCH_MODEL_V1.md) — bounded N/P MOS topology evaluation and five-state node resolution; not an analog solver.
- [Processor Fabric v1](PROCESSOR_FABRIC_V1.md) — bounded processor hierarchy, catalogue aggregation, dependency graph validation and deterministic advisory process-pool planning.
- [Processor Fabric v2 runtime](PROCESSOR_FABRIC_V2_INTEGRATION.md) — read-only OS topology collection, NUMA/cache-aware placement and typed hardware resource validation.
- [Processor Fabric v2 integration](PROCESSOR_FABRIC_V2_INTEGRATION.md) — topology/ISA evidence, NUMA/cache placement, resource ownership, Hardware AST bridge and independent backend contracts.
- [Processor Fabric catalogue schema](../schemas/pytyliki.processor-fabric-catalogues.v1.schema.json) — versioned summary of the CPU Suite, processor rules, hardware constructs, SystemArray sigils and Iron Core markers.
- [Pytyliki Hardware Language Extension 0.4](PYTYLIKI_HARDWARE_LANGUAGE_SPEC_0.4.md) — target profiles, memory/capability model, ISA, microarchitecture, RTL, simulation and Reaper IR boundary.
- [SystemArray sigil operators](SYSTEM_SIGIL_OPERATORS.md) — thirteen reserved operators, type signatures, effects and metadata-only frontend.
- [2026 processor systems programming trends](SYSTEM_PROGRAMMING_TRENDS_2026.md) — design rationale and external standards/tooling references.
- [Speculative hardware profiles](PYTYLIKI_SPECULATIVE_PROFILES.md) — compound Hyper-Switch and Epoch 4M reference examples with token mapping and implementation boundaries.
- [System-array syntax](SYSTEM_ARRAY_SYNTAX.md) — normalized `system(array)` aliases and framed syntax; syntax-only, no hardware access.
- [Machine-language frameworks](MACHINE_LANGUAGE_FRAMEWORKS.md) — open-ended declarative registry contract and 20 proposed framework descriptors.
- [Фреймворки машинного языка](MACHINE_LANGUAGE_FRAMEWORKS_RU.md) — русская спецификация состава, вызовов и ограничений.
- [Framework manifest](../contracts/pytyliki-machine-frameworks.v1.json) — versioned machine-readable catalogue; all entries are planned.
- [Report envelope](REPORT_ENVELOPE.md) — versioned output and evidence metadata.
- [Mathematical research workbench v1](MATHEMATICAL_RESEARCH_WORKBENCH_V1.md) — 51 bounded C11 kernels for 17 open mathematical problem areas; experimental evidence only.
- [Reaper integration](REAPER_INTEGRATION.md)
- [Processor IDE](PROCESSOR_IDE.md) — 100 engineering rules, 20 workspaces and target-aware debugging architecture.
- [IRON CORE v1](IRON_CORE.md) — 100 hardware-engineering rules and evidence gates.
- [Omega-Null](OMEGA_NULL.md) — experimental physics-inspired profile and physical capability boundaries. — opt-in policy and C ABI boundaries.
- [Reaper neural capacity evidence v1](REAPER_NEURAL_CAPACITY_EVIDENCE_V1.md) — bounded read-only resource evidence and deterministic ALLOW/DEFER/REJECT recommendations.

- [Reaper + Pytyliki native implementation target](REAPER_PYTYLIKI_ONLY_TARGET.md) — Pytyliki ownership, current bootstrap baseline and native-language retirement gates.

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

## Evidence and maturity

Describe behavior from source, build configuration, schemas, tests and CI evidence. Hardware discovery is read-only; benchmark numbers are local measurements. The embedded workbench is reference-only and does not imply physical MMIO mapping or firmware flashing. The native C ABI is opt-in and requires an explicitly trusted library.

**The index is navigation, not proof of implementation.** Mark partial or planned capabilities accordingly.

- [Processor domain and physical models](PYTYLIKI_PROCESSOR_DOMAIN.md) — processor lifecycle, DMA ownership, pipelines and unit-aware physical models.
