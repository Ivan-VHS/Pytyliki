![Ivan-VHS / Pytyliki](assets/ivan-vhs-brand.svg)

# Pytyliki

**Know the machine. Measure it honestly.**

Pytyliki is a local-first processor-systems workstation for systems developers, performance engineers and technical labs. It brings read-only hardware discovery, bounded CPU and memory workloads, source diagnostics, native utilities and structured reports into one inspectable workflow.

**Best for:** understanding a particular machine through repeatable local measurements—not chasing universal benchmark rankings.

**Signature workflow:** `Observe → Measure → Explain`

- Discover processor topology and usable instruction sets without changing system settings.
- Run bounded workloads with repeat counts, checksums and explicit integrity results.
- Keep evidence local and structured, with clear limits around hardware access and interpretation.

[First steps](docs/ONBOARDING.md) · [Capabilities](docs/FEATURES.md) · [Trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [Reaper native target](docs/REAPER_NATIVE_EXECUTION_TARGET_V1.md) · [Reaper stream primitives](docs/REAPER_STREAM_NATIVE_PRIMITIVES_V1.md)

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

---

## Project quality profile

The native C11 core provides a typed [project quality profile](docs/PROJECT_QUALITY_V1.md) with explicit specialization scope, interaction safeguards, numerical contracts, canonical naming, evidence-backed claims and sourced recognition measurements.

## Implementation status and evidence

The current project contract and source-backed checks define these boundaries:

| Area | Status | Scope |
|---|---|---|
| C11 processor discovery, bounded benchmark suites, memory and numerical primitives, static source diagnostics, versioned C ABI | `DONE` | Local inspection and caller-owned native interoperability |
| Embedded reference workbench and 20 low-level hardware framework contracts | `PARTIAL` | Bounded C11 reference contracts and fake/test backends; no physical MMIO/DMA backend, privileged target execution, firmware flashing or Pytyliki source compiler |
| Offline audio analysis | `PARTIAL` | Read-only analysis of in-memory mono/stereo float buffers; not a WAV processor, effect rack, synthesizer or real-time engine |

`DONE` requires shipped code and relevant verification. `PARTIAL` means only the stated slice is delivered. `STUB` means placeholder behavior, `MISSING` means absent from this repository, and `DEPRECATED` means superseded. A contract, catalog entry or roadmap item alone is not implementation evidence. See the [feature matrix](docs/FEATURES.md) and [engineering gates](docs/ENGINEERING.md).

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Windows desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![README parity](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml/badge.svg)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/readme-parity.yml)
[![MIT License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**Know your machine. Measure with bounds. Trust only evidence.**

Pytyliki is a local processor-systems workstation built around a native C11 core. It inspects processor capabilities and topology, runs bounded CPU and memory workloads, provides memory and numerical primitives, and validates source structure without executing the inspected program.

It turns machine-specific observations into structured results. It does not turn one run into a universal performance claim.

![Pytyliki Win32 workstation](assets/screenshots/pytyliki-workstation.png)

*Native Win32 workstation. The desktop application is Windows-only.*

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
./build/pytyliki-metrics --demo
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

### Sanitizer build (GCC / Clang)

~~~sh
cmake -S . -B build-sanitized -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DPYTYLIKI_ENABLE_SANITIZERS=ON
cmake --build build-sanitized --parallel
ctest --test-dir build-sanitized --output-on-failure
~~~

**Platform boundary:** repository CI builds and tests the C11 core/CLI on hosted Ubuntu and Windows runners, with a separate Linux ASan/UBSan job. The Win32 GUI is built only on Windows. The project does not claim ARM64 certification or specific minimum Windows/Linux releases in this README; other CPU/OS targets require independent build and test evidence.

## Capabilities

### Hardware & Measurements

- **Processor discovery.** Inspect CPU identity, logical topology, memory totals and available memory.
- **Instruction-set verification.** Report SSE, AVX, AVX2, AVX-512, AES and FMA flags, including OS-managed extended vector-state checks where applicable.
- **Bounded measurements.** Run CPU, memory and matrix workloads with fixed workload parameters, repeat counts, checksums and integrity reporting.
- **Explainable measurement models.** Compose validated TRACE inputs into a bounded, typed dependency graph; inspect provenance and publish derived values by atomic generation.

### Memory, Numerics & Diagnostics

- **Memory primitives.** Use typed views, overflow-checked slices, bounded arenas, rewind checkpoints and fixed-block pools.
- **Numerical building blocks.** Use native C11 operations for vectors, distances, geometry and quadratic forms.
- **Source diagnostics.** Inspect source structure and validate QCS syntax without executing or rewriting the inspected program.

### Embedded & Native Integration

- **Embedded references.** Inspect MCU profiles, memory budgets and starter templates. MMIO examples remain simulated unless a separately qualified physical backend is delivered.
- **Hardware contracts.** Explore bounded RAM/MMIO regions, target descriptors, access fences, clock/power requests and fixed-capacity interrupt dispatch through a fake/test backend.
- **20 native hardware frameworks.** Use the shared target/topology, memory-layout, DMA-descriptor, CPU/MMIO, IRQ, atomic, ABI, freestanding, capability and system-validation contracts. These are a C11 reference bridge with fake-backend tests, not a physical driver stack or a completed Pytyliki compiler. See [Native hardware frameworks v1](docs/NATIVE_HARDWARE_FRAMEWORKS_V1.md).
- **Native interoperability.** Integrate through a versioned C ABI with caller-owned buffers and explicit library selection. See the Reaper integration and report-envelope contracts.

## Built for controlled investigation

Pytyliki keeps observation, planning and mutation separate. Processor discovery is read-only; benchmark results describe one machine under one load and can change with temperature, power policy and background activity. They are not universal rankings.

The low-level hardware contract is a boundary model, not a device driver. Physical MMIO, DMA, firmware programming and privileged target operations require separate, target-qualified implementations and explicit authorization.

## Explore the toolkit

[Feature overview](docs/FEATURES.md) · [Architecture](docs/ARCHITECTURE.md) · [PFL dependency core](docs/PFL_DEPENDENCY_LANGUAGE_V1.md) · [Benchmark statistics](docs/BENCHMARK_STATISTICS.md) · [Embedded C workbench](docs/EMBEDDED_C.md) · [QCS inspection](docs/QCS_NATIVE.md) · [Documentation index](docs/README.md) · [First steps](docs/ONBOARDING.md)

For native integration, see [Reaper integration](docs/REAPER_INTEGRATION.md), the [Reaper native execution target v1](docs/REAPER_NATIVE_EXECUTION_TARGET_V1.md) (specified, not shipped), the [report envelope](docs/REPORT_ENVELOPE.md), the [security and trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md), and the [low-level engineering rules](docs/PYTYLIKI_LOW_LEVEL_100_RULES.md).

## In plain language

Pytyliki looks at a computer, records what it can observe and runs small, controlled tests. It does not repair, overclock, reconfigure or upgrade the machine. A benchmark is one measured run, not a promise about every computer. New readers can start with the [onboarding guide](docs/ONBOARDING.md).

## Engineering principles & contribution

Local by default. Bounded by design. Explicit at every hardware boundary. Keep every result explainable.

Read [CONTRIBUTING.md](CONTRIBUTING.md) before proposing changes. Report security vulnerabilities through [SECURITY.md](SECURITY.md). Pytyliki is distributed under the [MIT License](LICENSE).

