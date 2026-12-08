# Pytyliki — C11 processor diagnostics and measurement workstation

Pytyliki is a native C11 workstation for inspecting processor capabilities and running bounded, repeatable CPU, memory, and numerical measurements. It provides a command-line interface and a separate Windows desktop application for local hardware evidence and report generation.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop Build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

## What Pytyliki does

Pytyliki collects local processor facts, executes bounded diagnostic workloads, and reports the conditions and integrity information needed to interpret each result. It is designed for engineers who need inspectable measurements rather than universal hardware rankings.

## Capabilities

| Area | Implemented scope | Boundary |
|---|---|---|
| Processor profile | Identity, logical topology, memory and reported ISA capabilities | Read-only host inspection |
| Measurements | CPU, memory and numerical workload suites | Bounded local runs with repeat metadata and checksums |
| Reports | Versioned `pytyliki.report.v1` JSON envelope | Describes the observed machine and run |
| Memory | Checked views, slices, arenas and pools | Explicit bounds |
| Developer diagnostics | Source inspection and diagnostic output | Does not silently compile, execute or rewrite inspected source |
| Embedded contracts | MCU profiles and register/MMIO examples | Fake/test backend; no physical register access |

The core and CLI are portable C11 targets. The Win32 workstation is a separate desktop target.

## Architecture

```text
Host processor
    │
    ▼
Read-only profile ──► bounded measurement suites
                           │
                           ▼
                    checksums and statistics
                           │
                           ▼
                pytyliki.report.v1 JSON
```

Processor discovery does not change CPU registers, affinity, scheduling, voltage, frequency, firmware or devices. The project does not install drivers or flash firmware. Embedded MMIO, register and DMA examples use fake/test backends. Results depend on the machine, compiler, operating conditions and workload; they are not real-time guarantees or universal rankings.

## Requirements

- CMake 3.16 or newer.
- A C11 compiler: MSVC, GCC or Clang.
- Git.
- Windows for the native Win32 desktop target.

## Build and test

### Linux and single-configuration generators

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

### Windows with MSVC

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

For Visual Studio and other multi-configuration generators, executables are under `build/Release`.

## Run a diagnostic session

On Linux:

```sh
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
```

On Windows:

```powershell
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
.\build\Release\pytyliki.exe --profile --suite --repeat 3 --json
```

The profile command reports the detected processor identity, logical topology, memory and ISA flags. Repeated suites include run metadata and checksums; the first repetition is used as warm-up in the documented benchmark workflow.

## Build options

| CMake option | Default | Purpose |
|---|---:|---|
| `BUILD_TESTING` | Project default | Configure test targets |
| `PYTYLIKI_ENABLE_SANITIZERS` | `OFF` | Enable AddressSanitizer and UndefinedBehaviorSanitizer with GCC or Clang |
| `PYTYLIKI_ENABLE_RUST_EDAC` | `OFF` | Enable the optional read-only Linux EDAC adapter |
| `REAPER_SOURCE_DIR` | Empty | Explicit local Reaper source checkout for the optional PytyRe native bridge |

For sanitizer builds, use GCC or Clang and configure with `-DPYTYLIKI_ENABLE_SANITIZERS=ON`. Optional peer integrations are not fetched automatically; provide a local source path only when intentionally enabling that integration.

## Read the results correctly

A measurement is evidence about one machine, one build and one run. Record the workload and repeat settings when comparing results. ISA reporting includes operating-system extended-state checks; reporting a capability does not mean that every corresponding instruction was executed.

## Documentation

- [First build and result interpretation](docs/ONBOARDING.md)
- [Feature matrix and implementation boundaries](docs/FEATURES.md)
- [Architecture and data flow](docs/ARCHITECTURE.md)
- [Security and trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Documentation index](docs/README.md)

## Contributing and license

Read [CONTRIBUTING.md](CONTRIBUTING.md) before changing the C ABI, measurement behavior or benchmark contracts. Pytyliki is distributed under [Apache-2.0](LICENSE).
