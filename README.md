<!-- Pytyliki README · English (US) · maintained by Ivan-VHS -->
<div align="center">
<img src="assets/readme/hero-banner-dark.svg" alt="Pytyliki systems workbench hero artwork" width="100%" />
<img src="assets/readme/dashboard.svg" alt="Pytyliki dashboard visual" width="49%" />
<img src="assets/readme/workflow.svg" alt="Pytyliki workflow visual" width="49%" />

# Pytyliki — C11 Processor & Systems Workbench

**Inspect hardware. Measure bounded workloads. Understand low-level systems.**

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

<img src="https://img.shields.io/badge/C11-native_core-171717?style=for-the-badge" alt="C11 native core" />
<img src="https://img.shields.io/badge/CMake-3.16%2B-f0c94a?style=for-the-badge" alt="CMake 3.16+" />
<img src="https://img.shields.io/badge/Platforms-Windows%20%7C%20Linux-171717?style=for-the-badge" alt="Windows and Linux" />
<img src="https://img.shields.io/badge/README-4_languages-f0c94a?style=for-the-badge" alt="Four languages" />
</div>

Pytyliki is a native systems workbench for processor discovery, bounded hardware benchmarks, source diagnostics and low-level memory tooling. Its C11 core is designed for read-only inspection and controlled experiments rather than host administration.

## What it does

- Read-only hardware discovery for CPU, memory and usable instruction-set capabilities.
- Bounded CPU, memory and matrix workloads for local, hardware-dependent comparisons.
- Static source diagnostics that do not execute or rewrite inspected files.
- Bounded arenas, checkpoints and fixed-block pools for memory experiments.
- Versioned C ABI for explicitly configured native integrations.

## How the workbench is used

`Discover → inspect → run a bounded workload → review diagnostics and measurements → keep a reproducible record.`

## Technology

| Area | Details |
|---|---|
| Native core | C11 |
| Build system | CMake 3.16+ |
| Application logic and repository tooling | Reaper (.rpr) |
| Targets | Windows and Linux; desktop workbench is Windows-focused |
| Optional integrations | Rust EDAC and Reaper via CMake options |

## Build and test

Requirements: CMake 3.16+ and a C11-capable compiler.

**1. Configure**

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
```

**2. Build and test**

```bash
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Scope and safety

Benchmarks are bounded and hardware-dependent; results are not universal rankings. Source inspection does not execute the inspected program. Optional integrations are disabled unless selected at configure time.

## Documentation

- [Getting started](GETTING_STARTED.md)
- [Architecture](ARCHITECTURE.md)
- [Unified project contract](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Security](SECURITY.md)
- [Contributing](CONTRIBUTING.md)


The C11 workbench remains the low-level hardware authority; Reaper owns the workflow, policy, evidence contract and automation above it.

## Reaper-first architecture

Reaper (`.rpr`) is the canonical language for this repository's application logic, domain rules, workflow orchestration, validation, tests and developer tools. Native components are retained only for the documented platform, ABI, hardware, rendering, media or real-time boundaries. Python is not an accepted target dependency for shipped runtime or first-party tooling; remaining legacy paths are migration work and must be replaced behavior-first with parity evidence. See [Reaper-first architecture](docs/REAPER_FIRST_ARCHITECTURE_V1.md).

## Maintainer

[ Ivan-VHS ](https://github.com/Ivan-VHS) · [License](LICENSE)

<sub>Repository visuals: workbench views and the documented native workflow.</sub>

<!-- REPO_LAYOUT_START -->
## Repository Structure

| Path | Description |
| :--- | :--- |
| `src/` | Source code, core runtime, modules, apps, and platform components (35 moved) |
| `tests/` | Tests, conformance suites, benchmarks, audits, and verification evidence (3 moved) |
| `docs/` | Documentation, translations, architecture specs, sites, and licenses (53 moved) |
| `scripts/` | Build manifests, automation scripts, packaging, deploy, and release tooling (13 moved) |
| `config/` | Configuration files, dotfiles, contracts, schemas, policies, assets, and layout map (`config/LAYOUT_MAP.json`) (65 moved) |
| `.github/` | GitHub Actions workflows and repository automation |

> Full path mapping from the previous layout is recorded in [`config/LAYOUT_MAP.json`](config/LAYOUT_MAP.json).
<!-- REPO_LAYOUT_END -->
