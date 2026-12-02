# Pytyliki documentation

- [Pytyliki KREMNIY DAK Native Systems Profile v1](KREMNIY_DAK_NATIVE_SYSTEMS_PROFILE_V1.md) — typed addresses and frames, paging, MMIO, DMA ownership, IRQ restrictions, CPU state, scheduler and ABI constraints.

> Documentation review: 2026-12-02 · CMake project: 0.8.0 · Core language: C11

[English README](../README.md) · [Українська](../README.uk.md) · [Русский](../README.ru.md) · [简体中文](../README.zh-CN.md) · [Source](https://github.com/Ivan-VHS/Pytyliki) · [Issues](https://github.com/Ivan-VHS/Pytyliki/issues)

The language-specific project README is the entry point for product scope, safety boundaries, supported build environments and first commands. This index maps the implementation documentation and records where claims require source, build, test or CI evidence.

- [Architectural restructuring program v1](ARCHITECTURAL_RESTRUCTURING_PROGRAM_V1.md) — repository-specific module boundaries, dependency direction, migration gates and acceptance criteria.
- [Module-boundary registry](../.architecture/module-boundaries.v1.json) — current leaf targets, public dependency edges and remaining core hotspots.

- [Source decomposition v1](SOURCE_DECOMPOSITION_V1.md) — six C11 source modules, leaf contracts, compatibility aggregate and native extraction gates.

## Maturity and evidence

Use `DONE`, `PARTIAL`, `STUB`, `MISSING` and `DEPRECATED` as implementation states, not promotional labels. A `DONE` claim requires shipped source plus relevant verification; a reference contract or roadmap item is not enough. Keep fake/test hardware backends, analysis-only DSP, platform-specific builds and opt-in native loading visibly scoped. The root README provides the concise capability summary; focused contracts remain authoritative for details.

## Start here

- [Project overview](../README.md) — product purpose, safety contract, capabilities and verified build entry points.
- [First steps and result interpretation](ONBOARDING.md) — configure, build, run and understand a local diagnostic session.
- [Feature matrix](FEATURES.md) — implemented behavior and explicit boundaries.
- [Architecture](ARCHITECTURE.md) — component ownership and data flow.
- [PFL dependency language core v1](PFL_DEPENDENCY_LANGUAGE_V1.md) — native C11 typed measurement graph, atomic generations, provenance explanations and bounded observation.
- [Engineering gates](ENGINEERING.md) — build, quality and safety checks.
- [Benchmark statistics](BENCHMARK_STATISTICS.md) — measurement method and provenance.

## Repository OS integration

- [Repository OS adapter v1](REPOSITORY_OS_ADAPTER_V1.md) — specified read-only repository scanning, APT-first verification, dependency graph, snapshots and mirror diagnostics.
- [Repository OS evidence schema](../schemas/pytyliki.repository-os-evidence.v1.schema.json) — versioned observation envelope; schema presence is not implementation evidence.

## Core technical references

- [Memory arena](MEMORY_ARENA.md) — bounded allocation primitives.
- [QCS native inspection](QCS_NATIVE.md) — static syntax checks.
- [Programming mechanisms vocabulary v1](PROGRAMMING_MECHANISMS_V1.md) — Reaper-owned exact metadata labels mirrored for static inspection and documentation.
- [Report envelope](REPORT_ENVELOPE.md) — versioned output and evidence metadata.
- [Diagnostics C ABI v1](DIAGNOSTICS_C_ABI_V1.md) — caller-buffer interface and ABI boundaries.
- [Embedded C](EMBEDDED_C.md) — reference MCU profiles and simulated hardware descriptions.
- [100 low-level rules](PYTYLIKI_LOW_LEVEL_100_RULES.md) — implementation mapping, target contracts, maturity and verification boundaries.
- [Native hardware frameworks v1](NATIVE_HARDWARE_FRAMEWORKS_V1.md) — twenty named framework contracts, shared C11 reference API, fake-backend tests, hardware safety boundaries and Pytyliki migration gates.
- [Hardware rule engine](HARDWARE_RULE_ENGINE.md) — evidence-backed hardware findings and explicit action boundaries.
- [Reaper integration](REAPER_INTEGRATION.md) — current pinned CI policy integration and its boundaries.
- [Reaper Stream Native Primitives v1](REAPER_STREAM_NATIVE_PRIMITIVES_V1.md) — target bounded C11 kernels for stream processing, numerical stability and weighted projection; specified only.
- [Reaper native execution target v1](REAPER_NATIVE_EXECUTION_TARGET_V1.md) — specified future verified-IR/native-ABI boundary; not a shipped Reaper compiler backend. — current pinned CI policy integration and its boundaries.
- [Reaper native execution target v1](REAPER_NATIVE_EXECUTION_TARGET_V1.md) — specified future verified-IR/native-ABI boundary; not a shipped Reaper compiler backend.
- [Reaper + Pytyliki native implementation target](REAPER_PYTYLIKI_ONLY_TARGET.md) — Pytyliki ownership, current bootstrap baseline and native-language retirement gates.
- [Audio genre-envelope analysis v1](AUDIO_GENRE_FINGERPRINT_V1.md) — read-only matching of spectral, crest and stereo envelopes.
- [Offline audio DSP analysis core v1](AUDIO_DSP_CORE_V1.md) — separate bounded analysis library and its documented scope.

## Browse by topic

- [Architecture](clusters/architecture.md) · [Processor labs](clusters/processor-labs.md)
- [Quality evidence](clusters/quality-evidence.md) · [UI and visual system](clusters/ui-visual.md)
- [Federation](clusters/federation.md) · [Governance and planning](clusters/governance-planning.md)

## Shared engineering rules

- [Unified documentation standard](UNIFIED_DOCUMENTATION_STANDARD.md)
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
