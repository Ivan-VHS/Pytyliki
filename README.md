# Pytyliki
<p align="center"><img src="assets/ivan-vhs-brand.svg" alt="Ivan-VHS engineering portfolio — Pytyliki" width="100%"></p>

[Ivan-VHS brand standard](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_BRAND_STANDARD_V1.md)

<p align="center"><img src="assets/ivan-vhs-brand.svg" alt="Ivan-VHS — Pytyliki" width="100%"></p>

**Know your machine. Measure it carefully. Keep every result explainable.**

Pytyliki is the low-level systems language track of the Ivan-VHS ecosystem and a local processor-systems workstation built around a focused C11 core. It brings hardware discovery, repeatable CPU and memory measurements, source diagnostics and numerical tools into one deliberate workspace—so you can move beyond a spec sheet and work with evidence from the machine in front of you. The current C11 core and bounded syntax surfaces do not yet constitute a complete end-to-end Pytyliki compiler or physical hardware backend.

Pytyliki helps developers, system maintainers and technically curious users understand the machine they are working on. Its native C11 core combines processor and memory inventory, repeatable workloads, reliability evidence, source inspection and numerical utilities. Results stay local, bounded and traceable to the conditions under which they were collected.

[First-run guide](docs/ONBOARDING.md) · [Feature matrix](docs/FEATURES.md) · [Build and verify](#build-and-verify) · [Architecture](docs/ARCHITECTURE.md) · [Safety boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [Documentation](docs/README.md)

## What you can do

- **Understand the processor.** Inspect CPU identity, logical topology, memory and instruction-set capabilities. AVX-family reporting distinguishes hardware support from operating-system-enabled vector state.
- **Measure a workload.** Run bounded CPU, memory and matrix tests with warm-up separation, repeat counts, checksums and integrity indicators.
- **Inspect reliability evidence.** Review supported Windows WHEA-Logger events and Linux EDAC counter deltas without claiming that a system-wide event belongs to a particular application worker.
- **Review source without running it.** Use static diagnostics and QCS syntax inspection; inspected source is not executed or rewritten.
- **Work with native building blocks.** Use typed memory views, bounded arenas, pools, numerical operations, TRACE history and provenance-aware measurement models.
- **Export results.** Produce versioned JSON reports and integrate through an explicit C ABI with caller-owned buffers.
- **Use the Kaskad K3 utility.** The standalone native calculator supports strict radix-1000 syntax and checked arithmetic within signed 64-bit integers.

## What is included — and where the limits are

| Surface | Available scope | Important boundary |
|---|---|---|
| C11 core and CLI | Processor inventory, bounded workloads, reports and native utilities | Measurements describe one machine and one run; they are not universal rankings |
| Windows desktop | Native Win32 workstation | The GUI is Windows-only |
| Linux and Windows builds | Core/CLI build and test paths | Other CPU and operating-system targets need their own verification |
| Reliability and placement tools | Read-only evidence plus explicitly requested, reversible current-thread placement controls | No global CPU offlining or persistent system-wide tuning |
| Embedded and hardware models | Typed contracts, estimates and fake/test backends | No physical MMIO/DMA backend, firmware programmer or driver installer is shipped |
| Kaskad K3 calculator | Canonical formatting and checked signed arithmetic | The native calculator is bounded to signed int64; it is not arbitrary precision |

A capability is considered delivered only for the scope backed by source and relevant verification. The [feature matrix](docs/FEATURES.md) distinguishes implemented, partial, simulated and planned work.

## Build and verify

**Requirements:** CMake 3.16+, a C11 compiler (MSVC, GCC or Clang) and Git.

### Linux

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure

./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
~~~

### Windows — MSVC

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure

.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
~~~

With Visual Studio or another multi-configuration generator, executables are placed under build/Release. See [onboarding](docs/ONBOARDING.md) for the complete first-run walkthrough and [engineering gates](docs/ENGINEERING.md) for verification requirements.

## Read measurements correctly

A benchmark result belongs to one machine, build, configuration and moment. Temperature, power policy, background processes, memory pressure and workload parameters can change the outcome. Compare compatible runs and keep the reported checksums and integrity flags with the result.

The JSON report uses a versioned envelope. It is intended for inspection and explicit integration, not as a claim that one score predicts every real application.

## Safety and data handling

- Hardware inventory and reliability collection are local and read-only.
- Optional current-thread placement controls require an explicit request and are reversible; they do not disable CPUs globally.
- Pytyliki does not install or update drivers, change firmware, flash devices or alter voltage/frequency settings.
- Hardware-facing examples use reference contracts or fake/test backends unless a physical backend is explicitly documented as shipped.
- Imported profiles and source files are untrusted input. Tools are not silently installed or launched, and core diagnostics do not send automatic telemetry.

## Interface identity

Pytyliki's desktop presentation is part of the shared **MORA** visual system for Ivan-VHS applications. The ecosystem's theme names are **MORA Light** and **MORA Dark**. Processor and measurement indicators keep their own domain meaning; the visual theme does not change measurements or hardware behavior.

## Documentation, contribution and license

Start with the [documentation index](docs/README.md), [project quality profile](docs/PROJECT_QUALITY_V1.md) and [architecture](docs/ARCHITECTURE.md). Read [CONTRIBUTING.md](CONTRIBUTING.md) before proposing changes and use [SECURITY.md](SECURITY.md) for vulnerability reports.

The main Pytyliki project is distributed under the [MIT License](LICENSE). The native Kaskad K3 component retains its separate Apache-2.0 attribution and terms; see [third-party notices](THIRD_PARTY_NOTICES.md).

Pytyliki is distributed under [Apache-2.0](LICENSE).

## Shared visual system

This repository follows the [IVHS Triad 22 color system](design-system/IVHS_COLOR_SYSTEM_V1.md). Validate the canonical 22-color token contract with `python design-system/validate_palette.py`.

## Ecosystem mesh

This repository participates in the reciprocal [Ivan-VHS eight-repository mesh](docs/IVAN_VHS_EIGHT_REPOSITORY_MESH_V1.md). The local peer profile defines its exports, imports and boundaries; runtime integration is claimed only after pair-level verification.
