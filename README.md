# Pytyliki — C11 Processor & Systems Workbench

> A native systems workbench for processor discovery, bounded hardware benchmarks, source diagnostics, and low-level memory tooling.

**English (US)** · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

Pytyliki helps systems developers inspect a machine, measure selected workloads, and examine low-level source without turning an inspection tool into a host-management utility. The core is written in C11; CMake drives the native build, while Python supports repository tooling.

## What you can do

- **Inspect hardware:** discover CPU, memory, and usable instruction-set capabilities through read-only queries.
- **Measure bounded workloads:** run CPU, memory, and matrix tests for local, hardware-dependent comparisons.
- **Review source:** run static diagnostics on supported files without executing or rewriting the inspected source.
- **Work with memory primitives:** use bounded arenas, checkpoints, and fixed-block pools.
- **Integrate native code:** consume a versioned C ABI through explicitly configured integrations.
- **Explore reference workbenches:** use processor, embedded, and hardware-language reference models.

## Technology and platforms

| Area | Stack |
|---|---|
| Native core | C11 |
| Build system | CMake 3.16+ |
| Supporting tools | Python 3 |
| Optional integrations | Rust EDAC and Reaper, controlled by CMake options |
| Targets | Windows and Linux; the desktop workbench is Windows-focused |

## Build and test

Requirements: CMake 3.16 or newer and a C11 compiler.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The standard native build does not require the optional Rust EDAC or Reaper integrations.

## Scope and safety

Pytyliki is an observational workbench. Discovery and benchmarks do not change CPU topology, apply affinity, or modify privileged host settings. The control-policy library validates bounded plans and admission rules; it does not apply those plans to the host. Embedded profiles are reference models, not device programmers or firmware flashers.

## Documentation

- [Getting started](GETTING_STARTED.md)
- [Architecture](ARCHITECTURE.md)
- [Unified project contract](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Contributing](CONTRIBUTING.md) · [Security](SECURITY.md) · [License](LICENSE)

## Search terms

C11 systems programming · processor discovery · CPU capability inspection · hardware benchmarking · memory arenas · fixed-block allocators · source diagnostics · native C ABI · CMake systems workbench
