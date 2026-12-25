# Pytyliki

## Repository map

Compact navigation by function; all source paths remain unchanged.

- **Core:** [src/](src/) · [include/](include/) · [adapters/](adapters/) · [native/](native/)
- **Apps:** [desktop/](desktop/) · [control-center/](control-center/) · [ui/](ui/) · [mobile/](mobile/) · [mini-apps/](mini-apps/)
- **Contracts:** [contracts/](contracts/) · [schemas/](schemas/) · [data/](data/) · [spec/](spec/) · [language/](language/) · [reaper/](reaper/)
- **QA + docs:** [tests/](tests/) · [conformance/](conformance/) · [fixtures/](fixtures/) · [examples/](examples/) · [docs/](docs/)
- **Design + integration:** [assets/](assets/) · [design-system/](design-system/) · [integrations/](integrations/) · [federation/](federation/) · [frameworks/](frameworks/)
- **Engineering:** [.github/](.github/) · [cmake/](cmake/) · [scripts/](scripts/) · [tools/](tools/) · [.architecture/](.architecture/) · [.vhs/](.vhs/)
## What Pytyliki does

![PYTYLIKI — visual concept board](docs/uiux/concept-board.svg)

> **Visual concept:** [Open board](docs/uiux/concept-board.svg) · [Refresh specification](docs/uiux/CONCEPT_REFRESH_2026.md) — concept reference, not a live build screenshot.

**Unified UI/UX 2026:** shared components, accessibility and motion contract; [50-pattern product UX specification](docs/UTKA_UNIFIED_UI_UX_2026.md) (design inventory, not an implementation-status claim). The current desktop shell's seven-page implementation and exact window inventory are documented in [Imperial Noir Workbench redesign](docs/PYTYLIKI_WORKBENCH_IMPERIAL_NOIR_2026.md).

## Pytyliki Core language evolution

The repository includes a bounded, function-first Pytyliki Core source frontend and a deterministic typed SSA IR lowerer. The frontend checks explicit function signatures, intrinsic types, effects, acyclic calls, atomic ordering, constant bit ranges and bounded compile-time data generation. The IR stage preserves verified types and effects in stable output.

The source parser and IR lowerer are still C11 bootstrap components; this is **not yet a native machine-code compiler or runtime**. ABI lowering, instruction selection, object emission, relocations and linking remain separate qualification stages. The existing KREMNIY hardware/layout profile remains separate.

Build and check the language slice:

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki-source --parallel
ctest --test-dir build --output-on-failure -R 'pytyliki-core-(function-frontend|ssa-ir)-v1-tests'
./build/pytyliki-source check examples/function-first/checked_arithmetic.ptl
./build/pytyliki-source ir examples/function-first/checked_arithmetic.ptl
```

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)


## Desktop application

[**GitHub Releases — no Windows binary currently published**](https://github.com/Ivan-VHS/Pytyliki/releases)

The `desktop-build.yml` workflow is configured to build a portable desktop workbench and its native CLI dependency for version tags (`v*`). The current Releases page contains only `preview-2026-12-04` with no attached assets (checked 2026-12-22), so a Windows ZIP is not currently available to download. Build the Workbench from source using the commands below. The supported desktop path is a focused C11 adapter over the processor profile and bounded measurement APIs; it does not pull in the unreconciled historical all-command CLI.

The **native Control Center** is part of the Workbench: open **Вид и навигация → Открыть нативный Control Center** to search and browse repository components, inspect their status, and open checked local paths or GitHub entries. It uses Tk/ttk controls and the C11 path-policy helper; no local HTTP server or WebView is needed. The HTML/CSS/JavaScript pages remain an optional browser preview, not the required desktop application.

Build the native workbench backend and run the desktop UI from source:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
python -m pip install pyinstaller
python -m PyInstaller --noconfirm --clean --onefile --windowed --name Pytyliki-Workbench --add-binary "build/Release/pytyliki-workbench-cli.exe;bin" --add-data "catalogs/workbench-capabilities.v1.json;catalogs" --add-data "tools/memory_insights.py;tools" desktop/pytyliki_desktop.py
~~~

- [Function-first Core v1 specification](docs/PYTYLIKI_FUNCTION_FIRST_CORE_V1.md)
- [Native compiler integration v1](docs/PYTYLIKI_NATIVE_COMPILER_INTEGRATION_V1.md)
- [Function-first source example](examples/function-first/core_primitives.ptl)
- [Checked arithmetic example](examples/function-first/checked_arithmetic.ptl)
- [Language maturity and feature boundaries](docs/FEATURES.md)

## Install Pytyliki packages

Use the repository package installer for the desktop workbench and independently installable tools. From the repository root:

```sh
python .ivhs-package-manager/installer.py
python .ivhs-package-manager/installer.py list
python .ivhs-package-manager/installer.py install <package-id> --target ~/Applications/Pytyliki
python .ivhs-package-manager/installer.py verify --target ~/Applications/Pytyliki
```

The install root is `~/Applications/Pytyliki`; each package is placed in `<install-root>/<package-id>`. Choose an ID reported by `list`. The installer does not launch installed programs. See the [installer guide](.ivhs-package-manager/README.md) and [package catalogue](.ivhs-package-manager/catalog.json).

## Developer build and release

[**Pytyliki Workbench Windows x64 build workflow**](.github/workflows/desktop-build.yml) · [GitHub Releases](https://github.com/Ivan-VHS/Pytyliki/releases)

The desktop workflow builds the Workbench and its focused native CLI dependency; `v*` tags are configured to publish `Pytyliki-windows-x64.zip` to a GitHub Release. The supported desktop path is a focused C11 adapter over processor-profile and bounded-measurement APIs; it does not pull in the unreconciled historical all-command CLI. As of 2026-12-22, the published Releases page contains only `preview-2026-12-04` and no attached Windows binary.

## What is included — and where the limits are

| Surface | Available scope | Important boundary |
|---|---|---|
| C11 core and CLI | Processor inventory, bounded workloads, reports and native utilities | Measurements describe one machine and one run; they are not universal rankings |
| Windows desktop | Native Win32 workstation | The GUI is Windows-only |
| Linux and Windows builds | Core/CLI build and test paths | Other CPU and operating-system targets need their own verification |
| Reliability and placement tools | Read-only evidence plus explicitly requested, reversible current-thread placement controls | No global CPU offlining or persistent system-wide tuning |
| Embedded and hardware models | Typed contracts, estimates and fake/test backends | No physical MMIO/DMA backend, firmware programmer or driver installer is shipped |
| Kaskad K3 calculator | Canonical formatting and checked signed arithmetic | The native calculator is bounded to signed int64; it is not arbitrary precision |

Processor discovery remains read-only. The separate AETHER API adds read-only host power telemetry and an explicit reversible affinity lease for the calling thread only; it does not change voltage or frequency, freeze other processes, or write firmware. Embedded MMIO and DMA examples are test models; they do not access physical hardware.

## Build and verify

## AETHER-2X host power control

The initial native slice adds a shared telemetry ABI (0x00040200), read-only battery/power-source and online-CPU collection, bounded Eco/Survival/Quiet policy decisions, and a reversible current-thread affinity lease.

Run a read-only snapshot:

~~~sh
pytyliki-aetherctl --snapshot --json
~~~

The policy requires caller-supplied recent interaction, audio/network, thermal and idle-prediction context. Thread placement is opt-in; the caller must choose a permitted CPU from trusted topology evidence and restore the lease on the same thread.

| Subsystem | Current responsibility | Boundary |
|---|---|---|
| Processor profile | Identity, logical topology, memory and reported ISA capabilities | Host discovery |
| Thread affinity | Preview, apply and restore a pinned CPU for the calling thread | Reversible affinity lease; never changes the system-wide CPU set |
| Measurement suites | Bounded CPU, memory and numerical workloads | Results apply to the recorded host and run |
| Scoped CPU placement | Explicit per-thread affinity for a bounded benchmark run | OS-permitted CPUs only; previous thread affinity is restored |
| Result envelope | Versioned pytyliki.report.v1 JSON | Evidence record, not a universal ranking |
| Memory primitives | Checked views, slices, arenas and pools | Explicit bounds and caller-owned lifetimes |
| Source diagnostics | Inspect source and report diagnostics | Does not silently compile, run or rewrite inspected input |
| Embedded C Workbench | Projects, source editing, imported processor targets, toolchain providers, compile/link and build reports | External compiler required; no debugger or physical programmer bundled |
| Embedded memory analysis | GNU-style linker map sections, FLASH/RAM section budgets and overflow reporting | Requires region patterns and a map emitted by the selected linker |
| Embedded examples | MCU, register and MMIO contracts | Fake/test backend; no physical device access |

Processor discovery remains read-only. The separate host qualification command can temporarily change affinity for its calling thread only when explicitly requested with `--pin-cpu`; it restores the previous affinity before returning. Neither path changes registers, clock settings, voltage, firmware or device state. Embedded MMIO and DMA examples remain test models and do not access physical hardware.

The historical src/win_gui.c source remains excluded from the default build because it references a removed src/dsp.h interface. The supported Pytyliki Workbench is desktop/pytyliki_desktop.py: it provides local Embedded C project management and external-toolchain builds, alongside native host processor inspection and bounded measurements. It does not connect to or program physical devices.

## Data flow

~~~text
host processor
     |
     v
processor profile
     |
     +----> bounded measurement suites
                    |
                    v
             statistics + checksums
                    |
                    v
             pytyliki.report.v1
~~~

### Windows — MSVC

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

- CMake 3.16 or newer.
- A C11 compiler: GCC, Clang or MSVC.
- Git.
- Python 3.10+ and Tkinter for the desktop workbench (Tkinter ships with standard Windows Python distributions).
- Windows is the configured standalone desktop package target; a published Windows binary is not currently available.

## Unified CMake build and test presets

With CMake 3.20 or newer, the complete C11 workstation and CTest suite use one matching configure/build/test profile:

~~~sh
cmake --preset release
cmake --build --preset release --parallel 2
ctest --preset release
~~~

Run the full test suite with AddressSanitizer and UndefinedBehaviorSanitizer using `sanitized` instead of `release`. The existing direct CMake commands remain available for CMake 3.16–3.19.

## Build the supported native workbench

Windows with MSVC:

~~~powershell
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build --config Release --target pytyliki-workbench-cli
.\build\Release\pytyliki-workbench-cli.exe --profile --json
.\build\Release\pytyliki-workbench-cli.exe --suite --repeat 3 --json
~~~

With Visual Studio or another multi-configuration generator, executables are placed under build/Release. See [onboarding](docs/ONBOARDING.md) for the complete first-run walkthrough and [engineering gates](docs/ENGINEERING.md) for verification requirements.

## Read measurements correctly

A benchmark result belongs to one machine, build, configuration and moment. Temperature, power policy, background processes, memory pressure and workload parameters can change the outcome. Compare compatible runs and keep the reported checksums and integrity flags with the result.

The JSON report uses a versioned envelope. It is intended for inspection and explicit integration, not as a claim that one score predicts every real application.

- `--profile --json`: CPU identity, memory and ISA capability report.
- `--suite --repeat 1..10 --json`: one warm-up pass followed by bounded CPU, memory and matrix measurements with per-run checksums.
- `--suite --repeat 1..10 --affinity-group N --affinity-cpu N --json`: run the suite on a CPU selected from the current thread's allowed set; the prior affinity is restored before success is reported.
- `--profile --json` includes `profile.thread_affinity.allowed_processors`; choose only a listed processor.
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
| REAPER_SOURCE_DIR | Empty | Explicit local Reaper checkout for the optional PytyRe bridge |

Optional peer integrations are not downloaded automatically. Supply a trusted local source path when enabling one.

## Architecture and documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Processor Engineering Workbench v1](docs/PROCESSOR_ENGINEERING_WORKBENCH_V1.md) — proposed open-ended processor-target, Embedded C, toolchain, binary and hardware-provider direction.
- [Embedded C Workbench v1](docs/EMBEDDED_WORKBENCH_V1.md) — current project, target-import, toolchain/build and linker-memory workflow.
- [Feature matrix and implementation boundaries](docs/FEATURES.md)
- [Host hardware qualification v1](docs/HARDWARE_QUALIFICATION_V1.md) — active CPU and host-memory verification with explicit side-effect limits.
- [First build and result interpretation](docs/ONBOARDING.md)
- [Security and trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Documentation index](docs/README.md)
- [Contributing](CONTRIBUTING.md)

Pytyliki is distributed under [Apache-2.0](LICENSE).

Read [CONTRIBUTING.md](CONTRIBUTING.md) before changing the C ABI, measurement behavior or benchmark contracts. Pytyliki is distributed under [Apache-2.0](LICENSE).


## Native C11 + Swift reports

- [Getting started](GETTING_STARTED.md) — build, run, and verify the first supported workflow.
- [FAQ](FAQ.md) — answers to common beginner questions and project boundaries.


## Federated toolchain

Pytyliki publishes its native C11 verification stages in .vhs/toolchain.json. From a local Reaper checkout, run the unified matrix with:

~~~sh
python tools/federated_toolchain.py --project pytyliki
~~~

The component contract keeps Pytyliki's own documentation, architecture, CMake and CTest gates. See [VHS Federated Toolchain](docs/VHS_FEDERATED_TOOLCHAIN.md).


## Product core audit

The selected main-application modules, observed implementation status, source paths and productization gates are recorded in [PRODUCT_CORE_AUDIT_V1.json](product-core/PRODUCT_CORE_AUDIT_V1.json). The manifest is an audited selection and integration contract; its status labels do not claim runtime or release verification.
