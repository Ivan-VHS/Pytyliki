# Pytyliki

> **Product system:** [PRODUCT_SYSTEM.md](PRODUCT_SYSTEM.md)

**Главный центр приложения:** [Control Center](control-center/) · [Карта системы](CONTROL_CENTER.md).


![Pytyliki unified UI/UX hero](docs/uiux/hero.svg)

**Unified UI/UX 2026:** shared components, accessibility and motion contract; [50-pattern product UX specification](docs/UTKA_UNIFIED_UI_UX_2026.md) (design inventory, not an implementation-status claim).


**C11 processor diagnostics and repeatable measurement toolkit.**

Pytyliki inspects host processor capabilities and runs bounded CPU, memory and numerical workloads. It records machine facts, run configuration and result evidence. Users can work through the native CLI or the Pytyliki Workbench desktop UI.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)


## Desktop application

[**Download Pytyliki Workbench — Windows x64**](https://github.com/Ivan-VHS/Pytyliki/releases)

The portable release contains the desktop workbench and its native CLI dependency. Version tags (v*) build the ZIP and attach it to the GitHub Release. The supported desktop path is a focused C11 adapter over the processor profile and bounded measurement APIs; it does not pull in the unreconciled historical all-command CLI.

Build the native workbench backend and run the desktop UI from source:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
python -m pip install pyinstaller
python -m PyInstaller --noconfirm --clean --onefile --windowed --name Pytyliki-Workbench --add-binary "build/Release/pytyliki-workbench-cli.exe;bin" desktop/pytyliki_desktop.py
~~~

## Capabilities and limits

| Subsystem | Current responsibility | Boundary |
|---|---|---|
| Processor profile | Identity, logical topology, memory and reported ISA capabilities | Read-only host inspection |
| Measurement suites | Bounded CPU, memory and numerical workloads | Results apply to the recorded host and run |
| Result envelope | Versioned pytyliki.report.v1 JSON | Evidence record, not a universal ranking |
| Memory primitives | Checked views, slices, arenas and pools | Explicit bounds and caller-owned lifetimes |
| Source diagnostics | Inspect source and report diagnostics | Does not silently compile, run or rewrite inspected input |
| Embedded examples | MCU, register and MMIO contracts | Fake/test backend; no physical device access |

Processor discovery remains read-only. The separate host qualification command can temporarily change affinity for its calling thread only when explicitly requested with `--pin-cpu`; it restores the previous affinity before returning. Neither path changes registers, clock settings, voltage, firmware or device state. Embedded MMIO and DMA examples remain test models and do not access physical hardware.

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

## Build the supported native workbench

Windows with MSVC:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
.\build\Release\pytyliki-workbench-cli.exe --profile --json
.\build\Release\pytyliki-workbench-cli.exe --suite --repeat 3 --json
~~~

Linux with GCC or Clang:

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build --target pytyliki-workbench-cli
./build/pytyliki-workbench-cli --profile --json
./build/pytyliki-workbench-cli --suite --repeat 3 --json
~~~

The separate historical multi-command executable (`src/cli.c`) is retained for API reconciliation and is not used by the desktop release path. Do not use it as the workbench backend.

## Workbench commands

- `--profile --json`: read-only CPU identity, memory and ISA capability report.
- `--suite --repeat 1..10 --json`: one warm-up pass followed by bounded CPU, memory and matrix measurements with per-run checksums.
- JSON output uses the `pytyliki.report.v1` envelope.

## Run a host hardware qualification

Build the native qualification tool with the regular CMake build:

Windows (MSVC):

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --target pytyliki-hardware-check
.\build\Release\pytyliki-hardware-check.exe --json
~~~

Linux (GCC or Clang):

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel --target pytyliki-hardware-check
./build/pytyliki-hardware-check --json
~~~

The command runs a bounded CPU/integer and matrix workload, then writes deterministic patterns into a private heap allocation and reads every byte back. Defaults are 5 million CPU iterations, 8 MiB and two memory passes. You can tune the run with `--iterations N`, `--memory-mib 1..64` and `--passes 1..32`.

Optional `--pin-cpu N` temporarily changes affinity for **the calling thread only**. The prior affinity is held in a lease and restored before the command returns; the run fails visibly if affinity cannot be applied or restored. Do not use it when the selected CPU is outside the current thread's allowed CPU set.

This is an active host workload, not a physical DIMM certification or a device driver. It writes only process-owned heap memory. It does not write MMIO registers, DMA descriptors, MSRs, firmware, voltage or frequency controls, and it does not change persistent host settings. Timing and results describe only the exact host, build and parameters of that run.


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
- [Host hardware qualification v1](docs/HARDWARE_QUALIFICATION_V1.md) — active CPU and host-memory verification with explicit side-effect limits.
- [First build and result interpretation](docs/ONBOARDING.md)
- [Security and trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Documentation index](docs/README.md)
- [Unified documentation standard](docs/UNIFIED_DOCUMENTATION_STANDARD.md)
- [Documentation control](docs/DOCUMENTATION_CONTROL.md)
- [Contributing](CONTRIBUTING.md)

Pytyliki is distributed under [Apache-2.0](LICENSE).

## Shared visual system

This repository follows the [IVHS Triad 22 color system](design-system/IVHS_COLOR_SYSTEM_V1.md). Validate the canonical 22-color token contract with `python design-system/validate_palette.py`.


## New contributor resources

- [Getting started](GETTING_STARTED.md) — build, run, and verify the first supported workflow.
- [FAQ](FAQ.md) — answers to common beginner questions and project boundaries.
