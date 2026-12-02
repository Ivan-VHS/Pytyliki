# Pytyliki — Processor Engineering Workstation 0.7.0

**A local processor-systems workstation built around a bounded C11 core, a Windows desktop interface and portable command-line tools.**

> **Psychoporter 666** — architectural precision × exploratory energy × traceable evidence. [Shared documentation style](https://github.com/Ivan-VHS/DAK/blob/main/docs/PSYCHOPORTER_DOCUMENTATION_STYLE_V1.md).  
> **Editorial revision · 2026-11-28:** presentation and navigation updated; original authorship, license terms and third-party attribution are retained.


[![C11 CI](https://img.shields.io/github/actions/workflow/status/Ivan-VHS/Pytyliki/ci.yml?branch=main&label=C11%20CI)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml) [![Windows build](https://img.shields.io/github/actions/workflow/status/Ivan-VHS/Pytyliki/desktop-build.yml?branch=main&label=Windows%20build)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml) [![MIT](https://img.shields.io/github/license/Ivan-VHS/Pytyliki)](LICENSE)

> A local C11 workstation for processor discovery, bounded measurements, source diagnostics and versioned native interoperability.

**Project record:** Development · CMake project version 0.8.0 · C11 core · Windows desktop GUI · Windows/Linux core and CLI · MIT · **Documentation reviewed:** 2026-11-27 UTC

<p align="center"><img src="assets/readme/dashboard.svg" alt="Pytyliki project overview" width="100%"></p>
<p align="center"><a href="assets/screenshots/pytyliki-workstation.png"><img src="assets/screenshots/pytyliki-workstation.png" alt="Pytyliki workstation on Windows" width="100%"></a></p>

## Purpose and scope

**Scope:** processor and file inspection, bounded local analysis and advisory reports. Hardware discovery remains read-only. An explicit, reversible affinity lease may narrow only the calling Pytyliki worker to a logical processor already allowed by the OS; no system-wide scheduling, CPU online/offline, voltage, frequency or firmware settings are changed.

Hardware discovery does not change CPU scheduling, affinity, voltage, frequency, firmware, drivers or device configuration. Benchmarks are local observations, not universal performance rankings.

- CPU topology, ISA and memory inventory; bounded CPU/memory measurements and workload-partition examples.
- Periodic thread-fault analysis and bounded recovery plans for application-managed workers.
- Read-only WHEA/ETW and Linux EDAC telemetry, a checkpointed RAS evidence journal and reversible current-thread placement.
- Profile import and analysis, folded stacks and SVG flamegraphs.
- Source diagnostics, QCS syntax inspection and embedded-MCU FLASH/SRAM reference estimates.
- Versioned C ABI and structured reports with provenance and explicit limitations.

- **Processor inventory:** CPU topology, usable instruction-set features and memory information, including operating-system vector-state checks.
- **Bounded measurements:** repeatable CPU, memory and matrix workloads with explicit run limits and structured results.
- **Source inspection:** static diagnostics and QCS syntax validation; inspected source is not executed or rewritten.
- **Hardware syntax constructs:** a C11 structural frontend catalogs and checks the framing of twenty Pytyliki construct forms. It does not yet type-check, compile, execute, synthesize RTL or access hardware.
- **20-domain Processor Studio:** a bounded C11 model for twenty processor-engineering domains, checked logical address layout, register-state folding, optimistic transactions, deterministic four-worker plans, trace and Reaper-compatible JSON reports. It does not spawn threads or access physical buses, MMIO, DMA or firmware.
- **SystemArray sigil registry:** a versioned C11 metadata frontend catalogs thirteen hardware operators, their type signatures and effect contracts. It does not yet resolve overloads, evaluate plans or access hardware.
- **MOS switch-level model:** bounded N/P MOS ideal-switch networks with explicit high, low, floating, contended and indeterminate states. This is deterministic topology simulation, not analog/SPICE modelling or physical device access.
- **Processor Fabric v2 runtime:** read-only Windows processor-group and Linux sysfs inventory reports package/die/core/thread, NUMA and cache-sharing evidence with unknowns preserved. x86 ISA evidence separates hardware presence from OS usability. The advisory placement estimator accounts for NUMA locality, cache pressure, SMT sharing, bandwidth and load. Native validators check device identity, register maps, address ranges and DMA ownership; they do not map or access hardware.
- **System-array syntax:** a bounded C11 frontend normalizes the documented framed aliases to `system(array)`; syntax-only, with no execution or hardware access.
- **Numerical metrics:** C11 vector, distance, geometry and quadratic-form operations through a stable native API.
- **Memory utilities:** typed views, overflow-checked slices, bounded arenas, rewind checkpoints and fixed-block pools.
- **Native interoperability:** versioned C ABI v1 with caller-owned buffers; consumers must explicitly select a trusted library.
- **Embedded references:** MCU profiles, memory estimates, starter generation and simulated MMIO masks. These are reference tools, not physical memory mapping, device access or firmware flashing.
- **Toolchain inventory:** read-only discovery of available tools; discovered programs are not installed or launched.
- **Processor-language workbench:** 66 unique assembly, systems-language, VM/IR and HDL profiles; bounded structural checks, target compatibility and non-executing toolchain argument plans.

- **Reaper Robotics:** thirteen deterministic operation groups for sensor processing, geometry, kinematics, trajectories, actuator limits, PID control, axis synchronization, safety supervision, packet framing and simulation. Its register bank is an in-memory simulator and never accesses physical MMIO.

Requirements: CMake 3.16+, a C11 compiler (MSVC, GCC or Clang) and Git. The Win32 GUI and WHEA collector are Windows-only. The Linux EDAC adapter is optional and requires Rust stable/Cargo; Swift and Node.js 22 are needed only for their separate evidence consumers.

## Neural framework suite

The C11 core now includes six bounded neural frameworks: Sokk (feed-forward topology), Above AL (versioned contracts), Jumpju (opt-in SGD training), Diogo (batch inference), Ghostery (local-only privacy policy checks) and SELITOL (peer-contract validation). The v1 runtime uses caller-owned buffers and CPU-only dense networks; it does not claim GPU, transformer/generative execution or network-based federation. See [the suite contract](contracts/neuro-suite.v1.json) and [technical reference](docs/NEURO_SUITE.md).

## Build and verify

Requirements: CMake 3.16+, a C11 compiler (MSVC, GCC or Clang) and Git. The Win32 GUI is built on Windows. Python is optional for supplementary repository-contract tests; it is not the C11 runtime.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

Useful first runs on Linux:

~~~sh
./build/pytyliki --profile
./build/pytyliki --suite
./build/pytyliki --partition 10000 8 256
./build/pytyliki-metrics --demo
./build/pytyliki-mos --inverter low
./build/pytyliki-fabric --catalogues
~~~


Windows-only event-log inspection and bounded fault-history analysis:

```sh
./build/pytyliki --thread-recovery tests/fixtures/processor_thread_recovery.csv
./build/pytyliki --thread-recovery-demo
# Windows only: read WHEA Event Log metadata (read-only)
./build/pytyliki --ras-whea
```

PTFR emits advisory recovery decisions for application-managed workers. WHEA records remain system-level evidence; severity and worker attribution are not inferred.

## Specifications and integration

For GCC/Clang builds, AddressSanitizer and UndefinedBehaviorSanitizer can be enabled with `-DPYTYLIKI_ENABLE_SANITIZERS=ON`.

## Interfaces and ecosystem

| Interface | Role | Boundary |
|---|---|---|
| `pytyliki.c-abi.v1` | Native metrics API | Explicit library path; caller-owned buffers |
| `octa.pyramid.peer-mesh.v1` | Peer contract | Versioned metadata and explicit requests |
| Reaper | Optional metrics consumer | Native FFI is opt-in and requires a trusted ABI-compatible library |
| OPlague | Optional metrics consumer | Explicit trusted-library selection; no implicit loading |

Integrations do not grant hardware privileges or broaden the workstation's read-only discovery scope.

## Documentation

- [Feature overview](docs/FEATURES.md) · [Architecture](docs/ARCHITECTURE.md)
- [Benchmark statistics](docs/BENCHMARK_STATISTICS.md) · [Embedded C reference workbench](docs/EMBEDDED_C.md)
- [Processor language workbench](docs/PROCESSOR_LANGUAGE_WORKBENCH.md) — 66 unique processor-facing profiles, static inspection and inert build plans.
- [QCS native inspection](docs/QCS_NATIVE.md) · [Documentation index](docs/README.md)
- [Release process](docs/RELEASE.md) · [Report envelope](docs/REPORT_ENVELOPE.md)
- [Reaper integration](docs/REAPER_INTEGRATION.md) · [Shared ecosystem standards](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md)

## Security and contribution

Treat imported profiles and source files as untrusted input. Keep analysis bounded and deterministic. Do not add hidden network activity, privileged hardware changes, automatic tool installation or firmware/device writes.

Read [CONTRIBUTING.md](CONTRIBUTING.md) before proposing changes. Report security issues according to [SECURITY.md](SECURITY.md). This repository is licensed under [MIT](LICENSE).

---
<p align="center"><sub>Pytyliki · README review 2026-11-27 UTC</sub></p>

## Related mathematical research

The [Vyunenko Theory K3 v0.4.0 proposal](https://github.com/Ivan-VHS/Kaskad/pull/36) documents CRT splitting of the radix-1000 completion and unique infinite positional coefficient sequences. This is an external mathematical reference only; it does not add a runtime/build dependency or change this repository's behavior, APIs, formats or license. See [the local research note](docs/VYUNENKO_K3_RESEARCH_REFERENCE.md).
