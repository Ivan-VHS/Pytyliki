# Pytyliki

**Know your machine. Measure it carefully. Keep every result explainable.**

Pytyliki is a local processor-systems workstation built around a focused C11 core. It brings hardware discovery, repeatable CPU and memory measurements, source diagnostics and numerical tools into one deliberate workspace—so you can move beyond a spec sheet and work with evidence from the machine in front of you.

From instruction-set availability to bounded matrix workloads, Pytyliki turns low-level system details into structured results you can inspect, compare and use in your own tools.

**Core loop:** `Observe -> Measure -> Explain`

<p align="center"><img src="assets/pytyliki-hero.svg" alt="Pytyliki processor systems workstation: observe, measure and explain" width="100%"></p>

## Workbench visual preview

<p align="center"><img src="assets/readme/screenshots/workbench-preview.svg" alt="Pytyliki vector workstation preview with larger benchmark labels, memory and diagnostics panels" width="100%"></p>

<sub>Visual design concept, not a live benchmark capture. Numeric values and charts in the mockup are illustrative.</sub>

[Quick start](docs/ONBOARDING.md) · [Feature matrix](docs/FEATURES.md) · [Backend Runtime v1](docs/BACKEND_RUNTIME_V1.md) · [Backend function catalogue](docs/BACKEND_FUNCTION_CATALOG_V1.md) · [TRACE ledger](docs/PYTYLIKI_TRACE_LEDGER_V1.md) · [Architecture](docs/ARCHITECTURE.md) · [Trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [Documentation](docs/README.md) · [Visual profile](docs/VISUAL_PROFILE_1993_2026.md)

## Project quality profile

The native C11 core provides a typed [project quality profile](docs/PROJECT_QUALITY_V1.md) with explicit specialization scope, interaction safeguards, numerical contracts, canonical naming, evidence-backed claims and sourced recognition measurements.

Iron Syntax v2 is the canonical keyboard-first source surface for bounded structured record input. It uses lower-case ASCII words without symbol sequences; the C11 core itself remains a native library, not a general-purpose source compiler.

## What you can do

- **Identify the processor.** Inspect CPU model, vendor, logical topology, memory totals and reported ISA capabilities.
- **Check usable vector state.** AVX-family reporting accounts for OS-managed XCR0 state; capability reporting does not execute SIMD instructions.
- **Run bounded workloads.** Execute CPU, memory and matrix suites with repeat counts, warm-up separation, checksums and integrity flags.
- **Keep measurement history.** The bounded TRACE ledger stores validated measurements, assigns run order, rejects conflicting identities and compares the latest compatible pair without polling hardware or writing files.
- **Schedule bounded local work.** The cooperative backend runtime admits tasks into caller-owned fixed-capacity storage, enforces deadlines and cancellation between steps, and drains safely without creating hidden threads or network activity.
- **Inspect source safely.** Run static diagnostics and QCS syntax checks without executing or rewriting the inspected program.
- **Use native building blocks.** Work with typed memory views, bounded arenas, pools and numerical primitives.
- **Compute with Kaskad K3.** Use the standalone `pytyliki-k3` C11 program for strict radix-1000 parsing, canonical formatting and checked signed arithmetic; its exact domain is explicitly bounded to `int64`.
- **Exchange evidence.** Emit versioned JSON reports and integrate through an explicit C ABI with caller-owned buffers.

| Area | Status | Scope |
|---|---|---|
| C11 processor discovery, bounded CPU/memory benchmarks, memory and numerical primitives, static diagnostics, versioned C ABI | `DONE` | Local inspection and caller-owned native interoperability |
| Embedded workbench and 20 low-level hardware framework contracts | `PARTIAL` | C11 reference contracts and fake/test backend |
| Kaskad K3 canonical integer engine and CLI | `IMPLEMENTED` | Exact strict syntax and checked arithmetic inside signed `int64`; no arbitrary precision |
| Offline audio analysis | `PARTIAL` | Read-only mono/stereo float buffers held in memory |
| Physical MMIO/DMA, privileged target execution, firmware programming and a Pytyliki source compiler | Not shipped | Not implied by reference contracts |

`DONE` requires shipped code and relevant verification. `PARTIAL` means only the stated slice is delivered. `STUB` means placeholder behavior, `MISSING` means absent from this repository, and `DEPRECATED` means superseded. A contract, catalog entry or roadmap item alone is not implementation evidence. See the [feature matrix](docs/FEATURES.md) and [engineering gates](docs/ENGINEERING.md).

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Windows desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![README parity](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml)
[![MIT License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**Know your machine. Measure with bounds. Trust only evidence.**

Pytyliki is a local processor-systems workstation built around a native C11 core. It inspects processor capabilities and topology, runs bounded CPU and memory workloads, provides memory and numerical primitives, and validates source structure without executing the inspected program.

It turns machine-specific observations into structured results. It does not turn one run into a universal performance claim.

![Pytyliki enlarged-type vector workstation preview](assets/readme/screenshots/workbench-preview.svg)

*Vector design preview for the native workstation, not a live benchmark capture. The desktop application is Windows-only; displayed values are illustrative.*

### Example CLI output

The following is the output layout emitted by `--profile`; angle-bracketed fields are detected at runtime, not fixed reference values.

~~~text
Architecture: <runtime architecture>
CPU: <runtime CPU model>
Vendor: <runtime vendor>
Logical processors: <detected count>
Family/model: <family>/<model>
Physical memory: <MiB> MiB | available: <MiB> MiB
ISA: SSE2=<0|1> SSE4.2=<0|1> AVX-HW=<0|1> OSXSAVE=<0|1> AVX-OS=<0|1> AVX-usable=<0|1> AVX2-usable=<0|1> AVX512F-usable=<0|1> AES=<0|1> FMA-usable=<0|1> virtualization=<0|1>
AVX-family usable flags include OS-managed XCR0 vector-state validation; capability reporting does not execute SIMD instructions.
~~~

A three-run suite reports a warm-up separately from measured runs:

~~~text
Suite: 3 run(s), 1 warm-up | integer mean <ms> ms | checksum <value> | integrity <PASS|CHECK>
~~~

For structured output, `--profile --suite --repeat 3 --json` emits the versioned `pytyliki.report.v1` envelope. Its suite section uses `pytyliki.suite.v1` and includes per-run checksums, integrity flags and statistics.

## Safety contract

Pytyliki enforces explicit boundaries around hardware inspection and local workloads:

- **Read-only processor discovery.** Profiling reads processor identity, topology, memory and reported ISA state. It does not change CPU registers, scheduling, affinity, voltage or frequency.
- **No driver or firmware operations.** Pytyliki does not install, update or reconfigure drivers, flash firmware, or modify device configuration.
- **No hidden network activity.** Core diagnostics run locally and do not send automatic telemetry. Optional integrations require explicit selection and configuration.
- **Bounded workloads.** Diagnostic and benchmark paths use defined input, iteration or capacity limits. Measurements are observations, not real-time guarantees.
- **Simulation is not hardware access.** Embedded register and memory contracts use a fake/test backend. No physical MMIO/DMA backend or firmware programmer is implied by those reference models.
- **Untrusted inputs stay untrusted.** Imported profiles and inspected source files are treated as external data. Tools are not silently installed or launched.

## Get started

**Requirements:** CMake 3.16+, a C11 compiler (MSVC, GCC or Clang), and Git.

### Linux

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --partition 10000 8 256
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-k3 parse 50k0k
./build/pytyliki-k3 add 999k999 1
~~~

### Windows (MSVC)

~~~powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
.\build\Release\pytyliki.exe --partition 10000 8 256
~~~

For Visual Studio and other multi-configuration generators, executables are placed under `build/Release`. Single-configuration generators place them directly in `build`.

## Engineering and verification

The native build contract is [CMakeLists.txt](CMakeLists.txt); it registers the C11 core, optional libraries, CLI/GUI targets and CTest suite. Follow [CONTRIBUTING.md](CONTRIBUTING.md) for the canonical build/test commands. The [engineering governance standard](docs/ENGINEERING_GOVERNANCE_V1.md), [ADRs](docs/adr/README.md) and [mathematical traceability index](math/README.md) define module ownership, ABI and formula-to-code evidence.

## Engineering and verification

The native build contract is [CMakeLists.txt](CMakeLists.txt); the [engineering governance standard](docs/ENGINEERING_GOVERNANCE_V1.md), [ADRs](docs/adr/README.md) and [mathematical traceability index](math/README.md) define module ownership, ABI and formula-to-code evidence. Follow [CONTRIBUTING.md](CONTRIBUTING.md) for the exact CMake and CTest commands.

## Trust model

~~~sh
cmake -S . -B build-sanitized -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DPYTYLIKI_ENABLE_SANITIZERS=ON
cmake --build build-sanitized --parallel
ctest --test-dir build-sanitized --output-on-failure
~~~

**Platform boundary:** repository CI builds and tests the C11 core/CLI on hosted Ubuntu and Windows runners, with a separate Linux ASan/UBSan job. The Win32 GUI is built only on Windows. The project does not claim ARM64 certification or specific minimum Windows/Linux releases in this README; other CPU/OS targets require independent build and test evidence.

## Capabilities

- CPU topology, ISA and memory inventory; bounded CPU/memory measurements and workload-partition examples.
- Profile import and analysis, folded stacks and SVG flamegraphs.
- Source diagnostics, QCS syntax inspection and embedded-MCU FLASH/SRAM reference estimates.
- Versioned C ABI and structured reports with provenance and explicit limitations.
- **Kaskad K3 native calculator:** strict radix-1000 parsing, canonical formatting, checked integer addition/subtraction/multiplication, and a standalone `pytyliki-k3` CLI. Exact results are bounded to signed `int64`.

- **Processor discovery.** Inspect CPU identity, logical topology, memory totals and available memory.
- **Instruction-set verification.** Report SSE, AVX, AVX2, AVX-512, AES and FMA flags, including OS-managed extended vector-state checks where applicable.
- **Bounded measurements.** Run CPU, memory and matrix workloads with fixed workload parameters, repeat counts, checksums and integrity reporting.
- **Explainable measurement models.** Compose validated TRACE inputs into a bounded, typed dependency graph; inspect provenance and publish derived values by atomic generation.

### Memory, Numerics & Diagnostics

Start with [onboarding](docs/ONBOARDING.md), then explore [benchmark statistics](docs/BENCHMARK_STATISTICS.md), the [embedded C workbench](docs/EMBEDDED_C.md), [QCS inspection](docs/QCS_NATIVE.md) and [Reaper integration](docs/REAPER_INTEGRATION.md).
For the native Kaskad arithmetic program, see [K3 bounded native engine v1](docs/KASKAD_K3_BOUNDED_NATIVE_V1.md); it preserves the source theory's radix and canonical syntax while stating its finite integer domain.

The native K3 module is adapted from Kaskad mathematical semantics and retains its separate Apache-2.0 license; see [the K3 implementation boundary](docs/KASKAD_K3_BOUNDED_NATIVE_V1.md) and [third-party notices](THIRD_PARTY_NOTICES.md). The remainder of Pytyliki is distributed under the [MIT License](LICENSE).

Read [CONTRIBUTING.md](CONTRIBUTING.md) before proposing changes. Report vulnerabilities through [SECURITY.md](SECURITY.md).

Pytyliki is deliberately local and bounded. Hardware discovery is read-only: it does not change CPU scheduling, affinity, voltage, frequency, firmware, drivers or device configuration. Benchmarks describe a particular run on a particular machine; they are not universal performance rankings.

Imported profiles and source files are treated as untrusted input. Tools are discovered, not silently installed or launched. Hardware-facing examples remain reference contracts unless a physical backend is explicitly delivered.

## Get started

Hardware discovery does not change CPU scheduling, affinity, voltage, frequency, firmware, drivers or device configuration. Benchmarks are local observations, not universal performance rankings.

## Capabilities

- **Processor inventory:** CPU topology, usable instruction-set features and memory information, including operating-system vector-state checks.
- **Bounded measurements:** repeatable CPU, memory and matrix workloads with explicit run limits and structured results.
- **Source inspection:** static diagnostics and QCS syntax validation; inspected source is not executed or rewritten.
- **Hardware syntax constructs:** a C11 structural frontend catalogs and checks the framing of twenty Pytyliki construct forms. It does not yet type-check, compile, execute, synthesize RTL or access hardware.
- **SystemArray sigil registry:** a versioned C11 metadata frontend catalogs thirteen hardware operators, their type signatures and effect contracts. It does not yet resolve overloads, evaluate plans or access hardware.
- **MOS switch-level model:** bounded N/P MOS ideal-switch networks with explicit high, low, floating, contended and indeterminate states. This is deterministic topology simulation, not analog/SPICE modelling or physical device access.
- **Processor Fabric v2 runtime:** read-only Windows processor-group and Linux sysfs inventory reports package/die/core/thread, NUMA and cache-sharing evidence with unknowns preserved. x86 ISA evidence separates hardware presence from OS usability. The advisory placement estimator accounts for NUMA locality, cache pressure, SMT sharing, bandwidth and load. Native validators check device identity, register maps, address ranges and DMA ownership; they do not map or access hardware.
- **System-array syntax:** a bounded C11 frontend normalizes the documented framed aliases to `system(array)`; syntax-only, with no execution or hardware access.
- **Numerical metrics:** C11 vector, distance, geometry and quadratic-form operations through a stable native API.
- **Memory utilities:** typed views, overflow-checked slices, bounded arenas, rewind checkpoints and fixed-block pools.
- **Native interoperability:** versioned C ABI v1 with caller-owned buffers; consumers must explicitly select a trusted library.
- **Embedded references:** MCU profiles, memory estimates, starter generation and simulated MMIO masks. These are reference tools, not physical memory mapping, device access or firmware flashing.
- **Toolchain inventory:** read-only discovery of available tools; discovered programs are not installed or launched.

PCM16 WAV/DSP processing is not part of the current delivered Pytyliki core. See the project contract and feature documentation before depending on partial or planned capabilities.

## Build and verify

Requirements: CMake 3.16+, a C11 compiler (MSVC, GCC or Clang) and Git. The Win32 GUI is built on Windows. Python is optional for supplementary repository-contract tests; it is not the C11 runtime.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

Try the command-line tools:

~~~sh
./build/pytyliki --profile
./build/pytyliki --suite
./build/pytyliki --partition 10000 8 256
./build/pytyliki-metrics --demo
./build/pytyliki-k3 parse 50k0k
./build/pytyliki-k3 add 999k999 1
./build/pytyliki-k3 mul 50k0k 25
~~~

For GCC and Clang, enable AddressSanitizer and UndefinedBehaviorSanitizer with -DPYTYLIKI_ENABLE_SANITIZERS=ON.

- [Documentation index](docs/README.md) · [Release process](docs/RELEASE.md) · [Report envelope](docs/REPORT_ENVELOPE.md)
- [Reaper policy integration](docs/REAPER_INTEGRATION.md) is an optional CI validation example, not an application runtime dependency.
- [Kaskad K3 bounded native engine](docs/KASKAD_K3_BOUNDED_NATIVE_V1.md) documents exact syntax, arithmetic boundaries, provenance and conformance tests.
- [Third-party notices](THIRD_PARTY_NOTICES.md) preserves Kaskad's Apache-2.0 source attribution and license text.
- [Shared ecosystem standards](https://github.com/Ivan-VHS/DuckOS/blob/main/docs/SHARED_STANDARDS.md)

[Contributing](CONTRIBUTING.md) · [Security policy](SECURITY.md) · [MIT License](LICENSE) · [Third-party notices](THIRD_PARTY_NOTICES.md)
