# Pytyliki — C11 processor systems workstation and hardware diagnostics

> A native processor-systems toolkit for CPU capability discovery, repeatable benchmarks, memory diagnostics and explainable low-level measurements.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop Build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

Pytyliki is a C11 processor-systems workstation for developers who need to inspect a machine, measure bounded workloads and retain reproducible evidence. It combines a native core and CLI with processor topology, ISA reporting, memory and numerical diagnostics, source review and a Windows desktop surface.

<p align="center"><img src="assets/pytyliki-hero.svg" alt="Pytyliki processor systems workstation for observing, measuring and explaining hardware behavior" width="100%"></p>

<p align="center"><img src="assets/screenshots/pytyliki-workstation.png" alt="Saved Windows screenshot of the Pytyliki Processor Systems Workstation with processor diagnostics and measurement controls" width="100%"></p>

<sub>Saved native application capture committed on 2026-11-21. The latest Win32 live-capture build is currently failing; this screenshot is a saved repository snapshot, not a capture of the current commit.</sub>

## System overview

**Observe → Measure → Explain.** Pytyliki is designed for repeatable local measurements, not synthetic universal rankings.

- Read processor identity, logical topology, memory and reported ISA capabilities.
- Run bounded CPU, memory and numerical workloads with repeat counts and checksums.
- Emit structured pytyliki.report.v1 JSON output for downstream analysis.
- Inspect source and diagnostics without silently launching tools or changing system settings.
- Use a portable C11 core and CLI; the Win32 workstation is a separate desktop target.

## Engineering with clear boundaries

Pytyliki is deliberately read-only with respect to the host processor and firmware:

- It does not change CPU registers, affinity, scheduling, voltage or frequency.
- It does not install drivers, flash firmware or reconfigure devices.
- Embedded MMIO, register and DMA examples use fake/test backends; they are not physical hardware access.
- Results depend on the machine, build, operating conditions and workload. They are observations, not real-time guarantees or a universal ranking.
- ARM64 and untested platform combinations are not claimed as certified.

## Quick Start

**Requirements:** CMake 3.16+, a C11 compiler (MSVC, GCC or Clang) and Git.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-k3 parse 50k0k
./build/pytyliki-k3 add 999k999 1
~~~

### Windows (MSVC)

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

For Visual Studio or another multi-configuration generator, the Windows executable is under build/Release.

## Capabilities

- **CPU:** processor identity, logical topology, ISA flags and operating-system extended-state checks.
- **Benchmarks:** repeatable suites, warm-up separation, checksums and integrity reporting.
- **Memory:** bounded allocation and memory-workload diagnostics.
- **Numerics:** fixed-width and K3-oriented arithmetic tools with explicit representational limits.
- **Reports:** machine-readable JSON envelopes with versioned schemas.
- **Developer tools:** source inspection, diagnostics, trace and hardware-lab workflows.

Example commands after building are included in the Quick Start commands above.

## Build and verify

The CMake project also supports AddressSanitizer and UndefinedBehaviorSanitizer on GCC and Clang through the PYTYLIKI_ENABLE_SANITIZERS option. See the CMake configuration and onboarding guide for the sanitizer build profile.

The C11 CI, native desktop build and CodeQL badges above link to live Actions results. At the latest checked mainline run on 2026-12-08, C11 CI and the desktop build were failing while CodeQL completed successfully. The Win32 screenshot workflow also failed at the native GUI build step; the saved screenshot above is therefore not described as a fresh capture.

## Explore the workstation

- [First-build onboarding](docs/ONBOARDING.md) · [Feature matrix](docs/FEATURES.md)
- [Architecture](docs/ARCHITECTURE.md) · [Security and trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Backend Runtime v1](docs/BACKEND_RUNTIME_V1.md) · [TRACE ledger](docs/PYTYLIKI_TRACE_LEDGER_V1.md)
- [Engineering governance](docs/ENGINEERING_GOVERNANCE_V1.md) · [Documentation index](docs/README.md)

## Engineering principles

Measure only what the tool can observe. Bound every workload. Keep checksums and conditions with the result. Distinguish simulated hardware contracts from physical device access.

Read [CONTRIBUTING.md](CONTRIBUTING.md) before changing the C ABI, numerical behavior or benchmark contracts. Pytyliki is distributed under [Apache-2.0](LICENSE).