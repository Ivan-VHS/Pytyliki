# Pytyliki
<p align="center"><img src="assets/ivan-vhs-brand.svg" alt="Ivan-VHS engineering portfolio — Pytyliki" width="100%"></p>

[Ivan-VHS brand standard](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_BRAND_STANDARD_V1.md)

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

## Desktop application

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

Processor discovery remains read-only. The separate AETHER API adds read-only host power telemetry and an explicit reversible affinity lease for the calling thread only; it does not change voltage or frequency, freeze other processes, or write firmware. Embedded MMIO and DMA examples are test models; they do not access physical hardware.

## Build and verify

## AETHER-2X host power control

The initial native slice adds a shared telemetry ABI (0x00040200), read-only battery/power-source and online-CPU collection, bounded Eco/Survival/Quiet policy decisions, and a reversible current-thread affinity lease.

Run a read-only snapshot:

~~~sh
pytyliki-aetherctl --snapshot --json
~~~

The policy requires caller-supplied recent interaction, audio/network, thermal and idle-prediction context. Thread placement is opt-in; the caller must choose a permitted CPU from trusted topology evidence and restore the lease on the same thread.

See [AETHER-2X implementation boundaries](docs/AETHER_2X_POWER_CONTROL.md).

## Data flow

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

Pytyliki is distributed under [Apache-2.0](LICENSE).

## Sovereign repository operations

See [Sovereign repository operations](.ivhs/README.md) for origin auditing, verified offline Git bundles, guarded internal mirroring, and Forgejo migration procedures.
