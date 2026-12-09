# Pytyliki

**C11 processor diagnostics and repeatable measurement toolkit.**

Pytyliki inspects host processor capabilities and runs bounded CPU, memory and numerical workloads. It records machine facts, run configuration and result evidence. Users can work through the native CLI or the Pytyliki Workbench desktop UI.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)


## Desktop application

[**Download Pytyliki Workbench — Windows x64**](https://github.com/Ivan-VHS/Pytyliki/releases)

The portable release contains the desktop workbench and its native CLI dependency. Version tags (v*) build the ZIP and attach it to the GitHub Release. To run from source, build the native CLI with CMake and start `python desktop/pytyliki_desktop.py`.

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

The historical src/win_gui.c source remains excluded from the default build because it references a removed src/dsp.h interface. The supported Pytyliki Workbench is desktop/pytyliki_desktop.py: it invokes the verified native CLI for processor inspection and bounded measurements, and does not perform hardware tuning.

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
- Python 3.10+ and Tkinter for the desktop workbench (Tkinter ships with standard Windows Python distributions).
- Windows is the currently published standalone desktop package target.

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
| PYTYLIKI_BUILD_LEGACY_WIN32_GUI | OFF | Opt in to the superseded Win32 GUI source; it is not part of the supported workbench |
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