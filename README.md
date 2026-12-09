# Pytyliki

**C11 processor diagnostics and repeatable measurement toolkit.**

Pytyliki inspects host processor capabilities and runs bounded CPU, memory and numerical workloads. It records machine facts, run configuration and result evidence. The verified user workflow is the command-line application.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

## Capabilities and limits

| Subsystem | Current responsibility | Boundary |
|---|---|---|
| Processor profile | Identity, logical topology, memory and reported ISA capabilities | Read-only host inspection |
| Measurement suites | Bounded CPU, memory and numerical workloads | Results apply to the recorded host and run |
| Result envelope | Versioned pytyliki.report.v1 JSON | Evidence record, not a universal ranking |
| Memory primitives | Checked views, slices, arenas and pools | Explicit bounds and caller-owned lifetimes |
| Source diagnostics | Inspect source and report diagnostics | Does not silently compile, run or rewrite inspected input |
| Embedded examples | MCU, register and MMIO contracts | Fake/test backend; no physical device access |

Processor discovery does not change registers, clock settings, voltage, affinity, scheduling, firmware or devices. Embedded MMIO and DMA examples are test models; they do not access physical hardware.

The repository contains Win32 GUI source, but the GUI target is not part of the verified build path: src/win_gui.c references an unavailable src/dsp.h interface. The implemented offline DSP interface is src/audio_dsp.h. Do not treat the GUI source as a released desktop application.

## Data flow

~~~text
host processor
     |
     v
read-only profile
     |
     +----> bounded measurement suites
                    |
                    v
             statistics + checksums
                    |
                    v
             pytyliki.report.v1
~~~

A measurement is evidence about one host, build, workload and run. Record repeat settings when comparing results. An ISA capability report does not prove that every reported instruction was executed.

## Requirements

- CMake 3.16 or newer.
- A C11 compiler: GCC, Clang or MSVC.
- Git.
- Windows is required only for the native Win32 GUI target.

## Build and test

Linux or another single-configuration CMake generator:

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~

Windows with MSVC:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

Sanitizer build with GCC or Clang:

~~~sh
cmake -S . -B build-asan -DPYTYLIKI_ENABLE_SANITIZERS=ON -DBUILD_TESTING=ON
cmake --build build-asan --parallel
ctest --test-dir build-asan --output-on-failure
~~~

## Run a diagnostic session

Linux:

~~~sh
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
~~~

Windows:

~~~powershell
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
.\build\Release\pytyliki.exe --profile --suite --repeat 3 --json
~~~

The first repetition is treated as warm-up in the documented benchmark workflow. Keep run metadata and checksums with any report you publish.

## Build options

| Option | Default | Purpose |
|---|---:|---|
| BUILD_TESTING | Project default | Configure test targets |
| PYTYLIKI_ENABLE_SANITIZERS | OFF | Enable ASan and UBSan with GCC or Clang |
| PYTYLIKI_ENABLE_RUST_EDAC | OFF | Enable the optional read-only Linux EDAC adapter |
| REAPER_SOURCE_DIR | Empty | Explicit local Reaper checkout for the optional PytyRe bridge |

Optional peer integrations are not downloaded automatically. Supply a trusted local source path when enabling one.

## Architecture and documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Feature matrix and implementation boundaries](docs/FEATURES.md)
- [First build and result interpretation](docs/ONBOARDING.md)
- [Security and trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Documentation index](docs/README.md)
- [Contributing](CONTRIBUTING.md)

Pytyliki is distributed under [Apache-2.0](LICENSE).

## Sovereign repository operations

See [Sovereign repository operations](.ivhs/README.md) for origin auditing, verified offline Git bundles, guarded internal mirroring, and Forgejo migration procedures.
