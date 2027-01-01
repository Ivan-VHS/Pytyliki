<!-- Pytyliki README · English · top-tier repository identity v1 -->
<!-- Pytyliki / editorial README identity 2027 -->
<div align="center">
<img src="docs/brand/readme-cover-2027.svg" alt="Pytyliki editorial identity cover" width="100%" />
<h1>Pytyliki — C11 Processor &amp; Systems Workbench</h1>
<p><strong>A native workbench for discovering hardware, measuring bounded workloads and inspecting low-level systems.</strong></p>
<p><a href="README.md">English</a> · <a href="README.uk.md">Українська</a> · <a href="README.ru.md">Русский</a> · <a href="README.zh-CN.md">简体中文</a></p>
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

## Visual identity and evidence

The cover is an editorial brand asset, not a product screenshot. Architecture and workflow diagrams are identified as diagrams. A runtime screenshot is published only when it is captured from a named build and its commit, platform and capture context can be verified; concept art is never presented as runtime evidence.

---

> 见微知著，循证而行。
