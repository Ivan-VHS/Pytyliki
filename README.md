![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

# Pytyliki

**Know the machine. Measure it. Keep the evidence.**

Pytyliki is a local-first processor-systems workstation built around a native C11 core. It discovers CPU topology and usable instruction sets, runs bounded CPU and memory workloads, provides memory and numerical primitives, and inspects source structure without executing the inspected program.

**For:** systems developers, performance engineers and technical labs that need repeatable measurements of a specific machine—not universal benchmark rankings.

**Core loop:** `Observe → Measure → Explain`

[Quick start](docs/ONBOARDING.md) · [Feature matrix](docs/FEATURES.md) · [Architecture](docs/ARCHITECTURE.md) · [Trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [Engineering governance](docs/ENGINEERING_GOVERNANCE_V1.md) · [Documentation](docs/README.md)

[English](README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [简体中文](README.zh-CN.md)

---

## What you can do

- **Identify the processor.** Inspect CPU model, vendor, logical topology, memory totals and reported ISA capabilities.
- **Check usable vector state.** AVX-family reporting accounts for OS-managed XCR0 state; capability reporting does not execute SIMD instructions.
- **Run bounded workloads.** Execute CPU, memory and matrix suites with repeat counts, warm-up separation, checksums and integrity flags.
- **Inspect source safely.** Run static diagnostics and QCS syntax checks without executing or rewriting the inspected program.
- **Use native building blocks.** Work with typed memory views, bounded arenas, pools and numerical primitives.
- **Exchange evidence.** Emit versioned JSON reports and integrate through an explicit C ABI with caller-owned buffers.

## Implementation status

| Area | Status | Boundary |
|---|---|---|
| C11 processor discovery, bounded CPU/memory benchmarks, memory and numerical primitives, static diagnostics, versioned C ABI | `DONE` | Local inspection and caller-owned native interoperability |
| Embedded workbench and 20 low-level hardware framework contracts | `PARTIAL` | C11 reference contracts and fake/test backend |
| Offline audio analysis | `PARTIAL` | Read-only mono/stereo float buffers held in memory |
| Physical MMIO/DMA, privileged target execution, firmware programming and a Pytyliki source compiler | Not shipped | Not implied by reference contracts |

A contract or catalog is not implementation evidence. The hardware framework does not provide a physical driver stack. Offline audio analysis is not a WAV processor, effect rack, synthesizer or real-time engine. See [features](docs/FEATURES.md) and [engineering gates](docs/ENGINEERING.md).

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Windows desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)

## Quick start

Requirements: CMake 3.16+, a C11 compiler (MSVC, GCC or Clang) and Git.

### Linux

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
```

### Windows (MSVC)

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
```

For the native Windows workstation, see the [onboarding guide](docs/ONBOARDING.md). The GUI is Windows-only; the C11 core and CLI are built and tested in the repository's Linux and Windows CI. No ARM64 certification is claimed here.

## Engineering and verification

The native build contract is [CMakeLists.txt](CMakeLists.txt); it registers the C11 core, optional libraries, CLI/GUI targets and CTest suite. Follow [CONTRIBUTING.md](CONTRIBUTING.md) for the canonical build/test commands. The [engineering governance standard](docs/ENGINEERING_GOVERNANCE_V1.md), [ADRs](docs/adr/README.md) and [mathematical traceability index](math/README.md) define module ownership, ABI and formula-to-code evidence.

## Trust model

- **Read-only discovery.** Profiling does not change CPU registers, affinity, scheduling, voltage, frequency or device settings.
- **No driver or firmware actions.** Pytyliki does not install, update or reconfigure drivers or flash firmware.
- **Local by default.** Core diagnostics do not send automatic telemetry.
- **Bounded by design.** Workloads and memory operations have declared input, iteration or capacity limits.
- **Evidence over rankings.** Results describe one machine under one set of conditions. Temperature, power policy and background load affect measurements.

## FAQ

**Does Pytyliki optimize or reconfigure my PC?** No. Hardware discovery is read-only; benchmarks measure bounded workloads.

**Are benchmark results universal?** No. They describe a specific machine and run conditions. Checksums and integrity flags help explain the result; they do not make machines directly comparable without a controlled method.

**Is Pytyliki a programming language or a Reaper replacement?** No. It is a native C11 systems workstation and integration surface, not a second general-purpose language.

## Explore and contribute

Start with [onboarding](docs/ONBOARDING.md), then explore [benchmark statistics](docs/BENCHMARK_STATISTICS.md), the [embedded C workbench](docs/EMBEDDED_C.md), [QCS inspection](docs/QCS_NATIVE.md) and [Reaper integration](docs/REAPER_INTEGRATION.md).

Read [CONTRIBUTING.md](CONTRIBUTING.md) before proposing changes. Report vulnerabilities through [SECURITY.md](SECURITY.md). Pytyliki is distributed under the [MIT License](LICENSE).

**Operating principle:** local by default, bounded by design, explicit at every hardware boundary.
