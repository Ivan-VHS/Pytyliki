<!-- Pytyliki README · English · top-tier repository identity v1 -->
<div align="center">
<img src="config/assets/readme/hero-banner-dark.svg" alt="Pytyliki systems workbench hero artwork" width="100%" />
<img src="config/assets/readme/dashboard.svg" alt="Pytyliki dashboard visual" width="49%" />
<img src="config/assets/readme/workflow.svg" alt="Pytyliki workflow visual" width="49%" />

# Pytyliki — C11 Processor & Systems Workbench

**A native workbench for discovering hardware, measuring bounded workloads and inspecting low-level systems.**

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

<img src="https://img.shields.io/badge/Core-C11-171717?style=for-the-badge" alt="C11 native core" />
<img src="https://img.shields.io/badge/Build-CMake%203.16%2B-d4af37?style=for-the-badge" alt="CMake 3.16 or newer" />
<img src="https://img.shields.io/badge/Targets-Windows%20%7C%20Linux-171717?style=for-the-badge" alt="Windows and Linux targets" />
</div>

## Overview

Pytyliki is a C11 systems workbench for read-only processor and memory discovery, controlled hardware measurements, static source diagnostics and bounded memory experiments. It is designed to make low-level behavior inspectable without turning inspection into host administration.

## Core capabilities

- Read-only discovery of CPU, memory and available instruction-set capabilities.
- Bounded CPU, memory and matrix workloads for local, hardware-dependent measurements.
- Static source diagnostics that do not execute or rewrite inspected files.
- Bounded arenas, checkpoints and fixed-block pools for memory experiments.
- A versioned C ABI for explicitly configured native integrations.

## Workflow

Discover hardware → inspect capabilities → run a bounded workload → review diagnostics and measurements → keep a reproducible record.

## Quick start

CMake 3.16+ and a C11-capable compiler. Windows and Linux source workflows are supported; the desktop workbench is Windows-focused.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Requirements

**Native core:** C11 · **Build:** CMake 3.16+ · **Targets:** Windows and Linux (desktop workbench is Windows-focused)

## Engineering boundaries

Benchmark results depend on the host, compiler, build flags and workload; they are not universal rankings. Source inspection does not execute the inspected program. Optional Rust EDAC and Reaper integrations remain opt-in at configure time.

## Architecture ownership

The C11 workbench is the low-level hardware authority. Reaper owns higher-level workflows, policy, evidence contracts and automation.

## Documentation

Documentation and project guides

- [Getting started](docs/GETTING_STARTED.md)
- [Architecture](docs/ARCHITECTURE_2.md)
- [Unified project contract](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Security](docs/SECURITY.md)
- [Contributing](docs/CONTRIBUTING.md)
- [License](LICENSE)

## Build and test

Configure, build and run the native test suite:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Contributing and license

Contributions should follow [CONTRIBUTING.md](docs/CONTRIBUTING.md). Security reports belong under the process documented in [SECURITY.md](docs/SECURITY.md). The repository is distributed under the terms in [LICENSE](LICENSE).

---

<sub>Maintained by [Ivan-VHS](https://github.com/Ivan-VHS). Project visuals describe the workbench and its documented workflows; measurements remain hardware-dependent.</sub>
