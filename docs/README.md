# Pytyliki documentation


## 🧸 Kids’ Corner

**What is this?** This page is a map of Pytyliki’s manuals. It helps you find the right page without opening every file.

**How do I use it?** Pick the topic you need, open its link, and follow that page’s steps from top to bottom. Start with the project README for the big picture.

**Remember:** A list of features is not a promise that every planned feature is already ready. Check the status written on the page.

**Little dictionary:** index = a table of contents; feature = something the program can do; limit = something it cannot do.

> **Documentation review:** 2026-11-27 UTC · **CMake project:** 0.8.0 · **Core:** C11

[English README](../README.md) · [Українська](../README.uk.md) · [Русский](../README.ru.md) · [简体中文](../README.zh-CN.md) · [Source](https://github.com/Ivan-VHS/Pytyliki) · [Issues](https://github.com/Ivan-VHS/Pytyliki/issues)

Start with a language-specific project README for scope, supported platforms, build commands and maturity boundaries. The C11 core and CLI are built for Windows/Linux; the Win32 GUI is Windows-only.

## Key technical references

- [Feature matrix](FEATURES.md) — implemented behavior and explicit limits.
- [Architecture](ARCHITECTURE.md) — component ownership and data flow.
- [Engineering gates](ENGINEERING.md) — build, quality and safety checks.
- [Benchmark statistics](BENCHMARK_STATISTICS.md) — measurement method and provenance.
- [Memory arena](MEMORY_ARENA.md) — bounded allocation primitives.
- [Audio genre-envelope analysis v1](AUDIO_GENRE_FINGERPRINT_V1.md) — read-only matching of spectral, crest and stereo envelopes.
- [Offline audio DSP analysis core v1](AUDIO_DSP_CORE_V1.md) — bounded read-only audio metrics and companion-library contract.
- [Embedded C](EMBEDDED_C.md) — reference MCU profiles and simulated hardware descriptions.
- [100 low-level rules](PYTYLIKI_LOW_LEVEL_100_RULES.md) — implementation mapping, target contracts, maturity and verification boundaries.
- [QCS native inspection](QCS_NATIVE.md) — static syntax checks.
- [System-array syntax](SYSTEM_ARRAY_SYNTAX.md) — normalized `system(array)` aliases and framed syntax; syntax-only, no hardware access.
- [Workframe creation and autoscaling v1](WORKFRAME_AUTOSCALING_V1.md) — bounded C11 graph planning, caller-owned buffers and deterministic replica scaling.
- [Report envelope](REPORT_ENVELOPE.md) — versioned output and evidence metadata.
- [Reaper integration](REAPER_INTEGRATION.md)
- [IRON CORE v1](IRON_CORE.md) — 100 hardware-engineering rules and evidence gates.
- [Omega-Null](OMEGA_NULL.md) — experimental physics-inspired profile and physical capability boundaries. — opt-in policy and C ABI boundaries.
- [Reaper neural capacity evidence v1](REAPER_NEURAL_CAPACITY_EVIDENCE_V1.md) — bounded read-only resource evidence and deterministic ALLOW/DEFER/REJECT recommendations.

- [VHS Ecosystem 2035 — Pytyliki profile](VHS_ECOSYSTEM_2035_PROFILE.md) — C11 ownership of processor evidence, native measurements, low-level contracts and bounded DSP.
- [Reaper + Pytyliki native implementation target](REAPER_PYTYLIKI_ONLY_TARGET.md) — Pytyliki ownership, current bootstrap baseline and native-language retirement gates.

## Browse by topic

- [Architecture](clusters/architecture.md) · [Processor labs](clusters/processor-labs.md)
- [Quality evidence](clusters/quality-evidence.md) · [UI and visual system](clusters/ui-visual.md)
- [Federation](clusters/federation.md) · [Governance and planning](clusters/governance-planning.md)

## Shared engineering rules

- [Unified documentation standard](UNIFIED_DOCUMENTATION_STANDARD.md)
- [Engineering evolution framework](ENGINEERING_EVOLUTION_FRAMEWORK.md)
- [Repository evolution directives](REPOSITORY_EVOLUTION_DIRECTIVES.md)

## Evidence and maturity

Describe behavior from source, build configuration, schemas, tests and CI evidence. Hardware discovery is read-only; benchmark numbers are local measurements. The embedded workbench is reference-only and does not imply physical MMIO mapping or firmware flashing. The native C ABI is opt-in and requires an explicitly trusted library.

**The index is navigation, not proof of implementation.** Mark partial or planned capabilities accordingly.

## Repository structure

- [Repository structure profile](REPOSITORY_STRUCTURE_PROFILE.md) — maps the shared standard to the C11/CMake source, ABI, fixtures and CTest layout.

- [Five development directions — Pytyliki adaptation](FIVE_DIRECTIONS_ADAPTED.md) — processor workstation, read-only device evidence, native ABI, platform diagnostics and audio-analysis boundaries.

- [Reaper Flow Contract v1](FLOW_CONTRACT_V1.md) — bounded native validation of typed flow plans, ownership, effects and resource budgets.
