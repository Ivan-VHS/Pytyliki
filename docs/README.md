# Pytyliki documentation

## Executable implementation

- [Executable preservation and SASV kernels v1](EXECUTABLE_PRESERVATION_SASV_V1.md) — C11 fixity manifests and research-sample qualification with explicit non-authorization flags.


> Documentation review: 2026-12-01 · CMake project: 0.8.0 · Core language: C11

## Key pages
- [NEXUS system-service boundaries](NEXUS_SYSTEM_SERVICE_BOUNDARIES_V1.md) — service ownership and evidence limits.

The language-specific project README is the entry point for product scope, safety boundaries, supported build environments and first commands. This index maps the implementation documentation and records where claims require source, build, test or CI evidence.

- [Architectural restructuring program v1](ARCHITECTURAL_RESTRUCTURING_PROGRAM_V1.md) — repository-specific module boundaries, dependency direction, migration gates and acceptance criteria.
- [Processor Engineering Workbench v1](PROCESSOR_ENGINEERING_WORKBENCH_V1.md) — proposed open-ended processor target/board/provider model and staged Embedded C application workflow; roadmap, not shipped capability.
- [Embedded C Workbench v1](EMBEDDED_WORKBENCH_V1.md) — implemented project management, imported target descriptors, compiler/linker providers, build reports and GNU map memory accounting; see explicit limits.

## Environmental measurement research

- [AETHER-PULSE measurement bridge v1](AETHER_PULSE_MEASUREMENT_BRIDGE_V1.md) — proposed caller-owned export boundary for explicit local measurements; no background polling or remote telemetry.

- [Digital Necropolis preservation kernels v2](DIGITAL_NECROPOLIS_PRESERVATION_KERNELS_V2.md) — bounded native integrity, hashing, manifest, replica, migration, restoration and facility-measurement support.

- [Crystalline Pact SASV measurement extension](ENVIRONMENTAL_TELEMETRY_LCO_V1.md#crystalline-pact--alpha-genesis-measurement-extension) — bounded water-assay synchronization and reproducible numeric evidence; central ontology: [Kaskad CP v1](https://github.com/Ivan-VHS/Kaskad/blob/main/docs/CRYSTALLINE_PACT_ALPHA_GENESIS_V1.md).

- [LCO environmental telemetry and measurement kernels](ENVIRONMENTAL_TELEMETRY_LCO_V1.md) — proposed bounded numeric pipeline for synchronized sensor/laboratory records, thermal profiles, water assays, low-light modalities and growth series.

## Engineering governance

- [Engineering governance v1](ENGINEERING_GOVERNANCE_V1.md) — source of truth, CMake/CTest and file policy.
- [Architecture Decision Records](adr/README.md) — accepted boundaries for native ownership and ABI.
- [Mathematical traceability](../math/README.md) — selective algorithm-to-code references.
- [Architectural restructuring program](ARCHITECTURAL_RESTRUCTURING_PROGRAM_V1.md) — staged module isolation and dependency reduction.

## Engineering governance

- [Engineering governance v1](ENGINEERING_GOVERNANCE_V1.md) — source of truth, CMake/CTest and file policy.
- [Architecture Decision Records](adr/README.md) — native ownership and ABI boundaries.
- [Mathematical traceability](../math/README.md) — selected numerical and graph invariants.
- [Architectural restructuring](ARCHITECTURAL_RESTRUCTURING_PROGRAM_V1.md) — module isolation and migration gates.

## Maturity and evidence

Use `DONE`, `PARTIAL`, `STUB`, `MISSING` and `DEPRECATED` as implementation states, not promotional labels. A `DONE` claim requires shipped source plus relevant verification; a reference contract or roadmap item is not enough. Keep fake/test hardware backends, analysis-only DSP, platform-specific builds and opt-in native loading visibly scoped. The root README provides the concise capability summary; focused contracts remain authoritative for details.

- [Brand positioning and market communication](BRAND_POSITIONING_V1.md) — audience, product promise, naming and evidence-led promotion.

## Start here

- [Project overview](../README.md) — product purpose, safety contract, capabilities and verified build entry points.
- [First steps and result interpretation](ONBOARDING.md) — configure, build, run and understand a local diagnostic session.
- [Feature matrix](FEATURES.md) — implemented behavior and explicit boundaries.
- [Architecture](ARCHITECTURE.md) — component ownership and data flow.
- [PFL dependency language core v1](PFL_DEPENDENCY_LANGUAGE_V1.md) — native C11 typed measurement graph, atomic generations, provenance explanations and bounded observation.
- [Pytyliki language and DSL evolution v1](PYTYLIKI_LANGUAGE_DSL_EVOLUTION_V1.md) — maps workflow ideas across PFL, .shw, Iron Syntax, QCS, memory, SIMD and ABI without creating a general-purpose source language.
- [Engineering gates](ENGINEERING.md) — build, quality and safety checks.
- [Benchmark statistics](BENCHMARK_STATISTICS.md) — measurement method and provenance.
- [NTSR / КНФ-20 scientific corpus review](https://github.com/Ivan-VHS/DAK/blob/main/docs/SCIENTIFIC_CORPUS_REVISION_STANDARD_V1.md) — provenance, terminology, dimensional consistency, reproducibility and semantic compaction for hardware, diagnostics and measurable claims (dependency: DAK #282).

## ABI, target and KREMNIY conformance

- [Pytyliki Spec v1.0](SPEC-PYTYLIKI-v1.0.md) — target, ABI, layout, address-domain and memory rules.
- [KREMNIY v1](KREMNIY-v1.md) — hardware-first profile boundary and maturity.
- [ABI layout schema](../spec/abi-layout.v1.schema.json) — machine-readable layout descriptor.
- [x86_64 SYSV64 freestanding/no_alloc profile](../spec/targets/x86_64-sysv64-freestanding-noalloc.v1.json) — exact target metadata.
- [ABI layout conformance manifest](../spec/conformance/abi-layout/manifest.v1.json) — 12 positive/negative cases and C-test traceability.
- [RFC template](RFC_TEMPLATE.md) — ABI, target, hardware-domain and evidence requirements.
- [Changelog](../CHANGELOG.md) — candidate and published release history.

## Core technical references

- [Memory arena](MEMORY_ARENA.md) — bounded allocation primitives.
- [QCS native inspection](QCS_NATIVE.md) — static syntax checks.
- [Iron Syntax v2](IRON_SYNTAX_V2.md) — phone-keyboard-friendly ASCII record language; v1 punctuation format is deprecated.
- [Programming mechanisms vocabulary v1](PROGRAMMING_MECHANISMS_V1.md) — Reaper-owned exact metadata labels mirrored for static inspection and documentation.
- [Report envelope](REPORT_ENVELOPE.md) — versioned output and evidence metadata.
- [Diagnostics C ABI v1](DIAGNOSTICS_C_ABI_V1.md) — caller-buffer interface and ABI boundaries.
- [Embedded C](EMBEDDED_C.md) — reference MCU profiles and simulated hardware descriptions.
- [Virtual MCU programmer v1](EMBEDDED_VIRTUAL_PROGRAMMER_V1.md) — bounded C11 Flash model, protected regions, page writes and read-back verification.
- [100 low-level rules](PYTYLIKI_LOW_LEVEL_100_RULES.md) — implementation mapping, target contracts, maturity and verification boundaries.
- [Pytyliki / KREMNIY Spec v1](SPEC_PYTYLIKI_V1.md)
- [KREMNIY v1 quick start](KREMNIY_QUICKSTART.md) — build, run `.ptl` fixtures and inspect the deterministic ELF64 probe. — x86_64 SysV64 LP64 source subset, address domains, layout contracts, diagnostics and ELF64 probe status.
- [RFC template](RFC_TEMPLATE.md) — review process for language, ABI, target and cross-repository changes.
- [Native hardware frameworks v1](NATIVE_HARDWARE_FRAMEWORKS_V1.md) — twenty named framework contracts, shared C11 reference API, fake-backend tests, hardware safety boundaries and Pytyliki migration gates.
- [Hardware rule engine](HARDWARE_RULE_ENGINE.md) — evidence-backed hardware findings and explicit action boundaries.
- [Reaper integration](REAPER_INTEGRATION.md) — current pinned CI policy integration and its boundaries.
- [Reaper Backend Binding v1](REAPER_BACKEND_BINDING_V1.md) — Pytyliki native-provider role, C ABI/DABI64 boundary and host-issued capability requirements.
- [Reaper Stream Native Primitives v1](REAPER_STREAM_NATIVE_PRIMITIVES_V1.md) — target bounded C11 kernels for stream processing, numerical stability and weighted projection; specified only.
- [Reaper native execution target v1](REAPER_NATIVE_EXECUTION_TARGET_V1.md) — specified future verified-IR/native-ABI boundary; not a shipped Reaper compiler backend. — current pinned CI policy integration and its boundaries.
- [Reaper native execution target v1](REAPER_NATIVE_EXECUTION_TARGET_V1.md) — specified future verified-IR/native-ABI boundary; not a shipped Reaper compiler backend.
- [Reaper Stream Native Primitives v1](REAPER_STREAM_NATIVE_PRIMITIVES_V1.md) — target bounded C11 kernels for stream processing, numerical stability and weighted projection; specified only.
- [Reaper + Pytyliki native implementation target](REAPER_PYTYLIKI_ONLY_TARGET.md) — Pytyliki ownership, current bootstrap baseline and native-language retirement gates.
- [Audio genre-envelope analysis v1](AUDIO_GENRE_FINGERPRINT_V1.md) — read-only matching of spectral, crest and stereo envelopes.
- [Offline audio DSP analysis core v1](AUDIO_DSP_CORE_V1.md) — separate bounded analysis library and its documented scope.
- [GENREFLOW optional audio-analysis boundary v1](GENREFLOW_AUDIO_ANALYSIS_BOUNDARY_V1.md) — strict separation between Reaper genre/compiler ownership, VentuSample offline DSP and Pytyliki read-only rendered-buffer analysis.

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

Describe behavior from source, build configuration, schemas, tests and CI evidence. Processor discovery is read-only; benchmark values are local measurements. Embedded register and memory models use a fake/test backend unless a separately qualified physical implementation is explicitly present. The native C ABI is opt-in and requires an explicitly selected trusted library.

**The index is navigation, not proof of implementation.** Mark partial, simulated and planned capabilities accordingly.

## Repository structure

- [Repository structure profile](REPOSITORY_STRUCTURE_PROFILE.md) — maps the shared standard to the C11/CMake source, ABI, fixtures and CTest layout.
- [Five development directions — Pytyliki adaptation](FIVE_DIRECTIONS_ADAPTED.md) — processor workstation, read-only device evidence, native ABI, platform diagnostics and hardware boundaries.
- [Reaper Flow Contract v1](FLOW_CONTRACT_V1.md) — bounded native validation of typed flow plans, ownership, effects and resource budgets.

- [Iron Syntax v2](IRON_SYNTAX_V2.md) — plain lower-case word records without decorative punctuation.
- [system_array syntax v2](SYSTEM_ARRAY_SYNTAX.md) — one canonical mobile-friendly directive spelling.

- [QCS source syntax v2](QCS_SOURCE_SYNTAX_V2.md) — ASCII keyword frames, simple attributes and mobile-friendly examples.
