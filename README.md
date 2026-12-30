# Pytyliki
<p align="center"><img src="assets/ivan-vhs-brand.svg" alt="Ivan-VHS engineering portfolio — Pytyliki" width="100%"></p>

![Ivan-VHS](assets/ivan-vhs-brand.svg)

**C11 processor control, diagnostics and repeatable measurement toolkit.**

## What Pytyliki does

Pytyliki is the low-level systems language track of the Ivan-VHS ecosystem and a local processor-systems workstation built around a focused C11 core. It brings hardware discovery, repeatable CPU and memory measurements, source diagnostics and numerical tools into one deliberate workspace—so you can move beyond a spec sheet and work with evidence from the machine in front of you. The current C11 core and bounded syntax surfaces do not yet constitute a complete end-to-end Pytyliki compiler or physical hardware backend.

Pytyliki helps developers, system maintainers and technically curious users understand the machine they are working on. Its native C11 core combines processor and memory inventory, repeatable workloads, reliability evidence, source inspection and numerical utilities. Results stay local, bounded and traceable to the conditions under which they were collected.

## Pytyliki Core language evolution

The repository now includes the first bounded, function-first Pytyliki Core source frontend. It checks explicit function signatures, intrinsic types, effects, acyclic calls, atomic ordering, constant bit ranges and limited compile-time data generation.

This is a bootstrap parser/type checker, **not yet a native compiler or runtime**. The existing KREMNIY hardware/layout profile remains separate.

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki-source-check pytyliki-source-frontend-tests
ctest --test-dir build --output-on-failure -R 'pytyliki-core-function-'
./build/pytyliki-source-check examples/function-first/core_primitives.ptl
~~~

- [Function-first Core v1 specification](docs/PYTYLIKI_FUNCTION_FIRST_CORE_V1.md)
- [Function-first source example](examples/function-first/core_primitives.ptl)
- [Language maturity and feature boundaries](docs/FEATURES.md)

## Desktop build and release

[**Pytyliki Workbench Windows x64 build workflow**](.github/workflows/desktop-build.yml) · [GitHub Releases](https://github.com/Ivan-VHS/Pytyliki/releases)

The desktop workflow builds the Workbench and its focused native CLI dependency; `v*` tags publish `Pytyliki-windows-x64.zip` to a GitHub Release. The supported desktop path is a focused C11 adapter over processor-profile and bounded-measurement APIs; it does not pull in the unreconciled historical all-command CLI. As of 2026-12-09, the published Releases page contains only a source-only preview and no attached Windows binary.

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
| Embedded examples | MCU, register and MMIO contracts | Fake/test backend; no physical device access |

Processor discovery remains read-only. A user may explicitly pin the calling benchmark thread to one logical processor already permitted by the operating system; the native lease saves and restores that thread's previous affinity. This does not change the process-wide CPU set or any other thread. Embedded MMIO and DMA examples remain test models; they do not access physical hardware.

The historical src/win_gui.c source remains excluded from the default build. The supported Pytyliki Workbench is desktop/pytyliki_desktop.py: it invokes the verified native CLI for processor inspection and bounded measurements, and does not perform hardware tuning.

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

- CMake 3.16 or newer.
- A C11 compiler: GCC, Clang or MSVC.
- Git.
- Python 3.10+ and Tkinter for the desktop workbench (Tkinter ships with standard Windows Python distributions).
- Windows is the currently published standalone desktop package target.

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


## Build options

| Option | Default | Purpose |
|---|---:|---|
| BUILD_TESTING | Project default | Configure test targets |
| PYTYLIKI_ENABLE_SANITIZERS | OFF | Enable ASan and UBSan with GCC or Clang |
| PYTYLIKI_ENABLE_RUST_EDAC | OFF | Enable the optional Linux EDAC counter provider |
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

## Sovereign repository operations

This repository follows the [IVHS Triad 22 color system](design-system/IVHS_COLOR_SYSTEM_V1.md). Validate the canonical 22-color token contract with `python design-system/validate_palette.py`.


## Folder Command Deck

- [Getting started](GETTING_STARTED.md) — build, run, and verify the first supported workflow.
- [FAQ](FAQ.md) — answers to common beginner questions and project boundaries.

## Repository engineering completeness

The project-specific 0→100 acceptance map is maintained in [REPOSITORY_ENGINEERING_COMPLETENESS_V1.md](docs/REPOSITORY_ENGINEERING_COMPLETENESS_V1.md). Its machine-readable path and workflow contract is [repository-completeness.v1.json](repository-completeness.v1.json), checked by `python tools/verify_repository_completeness.py`.
