# Pytyliki — Processor Engineering Workstation 0.7.0

**A local processor-systems workstation built around a bounded C11 core, a Windows desktop interface and portable command-line tools.**

<p align="center">
  <img src="assets/readme/dashboard.svg" alt="Pytyliki architecture and capability overview" width="100%">
</p>

> A local C11 workstation for processor discovery, bounded measurements, source diagnostics and versioned native interoperability.

**Project record:** Development · CMake project version 0.8.0 · C11 core · Windows desktop GUI · Windows/Linux core and CLI · MIT · **Documentation reviewed:** 2026-11-27 UTC

<p align="center"><img src="assets/readme/dashboard.svg" alt="Pytyliki project overview" width="100%"></p>
<p align="center"><a href="assets/screenshots/pytyliki-workstation.png"><img src="assets/screenshots/pytyliki-workstation.png" alt="Pytyliki workstation on Windows" width="100%"></a></p>

## Purpose and scope

**Scope:** processor and file inspection, bounded local analysis and advisory reports. Hardware discovery remains read-only. An explicit, reversible affinity lease may narrow only the calling Pytyliki worker to a logical processor already allowed by the OS; no system-wide scheduling, CPU online/offline, voltage, frequency or firmware settings are changed.

Hardware discovery does not change CPU scheduling, affinity, voltage, frequency, firmware, drivers or device configuration. Benchmarks are local observations, not universal performance rankings.

- CPU topology, ISA and memory inventory; bounded CPU/memory measurements and workload-partition examples.
- Periodic thread-fault analysis and bounded recovery plans for application-managed workers.
- Read-only Windows WHEA and Linux EDAC evidence adapters with a SHA-256 audit chain.
- Optional current-worker affinity leases and Swift/TypeScript evidence consumers.
- Profile import and analysis, folded stacks and SVG flamegraphs.
- Source diagnostics, QCS syntax inspection and embedded-MCU FLASH/SRAM reference estimates.
- Versioned C ABI and structured reports with provenance and explicit limitations.

See [Features](docs/FEATURES.md), [Architecture](docs/ARCHITECTURE.md), [Benchmark statistics](docs/BENCHMARK_STATISTICS.md), [Embedded C](docs/EMBEDDED_C.md) and [QCS](docs/QCS_NATIVE.md), [Processor Thread Fault Recovery](docs/PROCESSOR_THREAD_RECOVERY.md) and [Platform Adapters](docs/PLATFORM_ADAPTERS.md).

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
~~~

On Windows, use the corresponding executable under the selected CMake configuration directory, for example `build/Release/pytyliki.exe`.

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
- [QCS native inspection](docs/QCS_NATIVE.md) · [Documentation index](docs/README.md) · [Reaper Robotics](docs/REAPER_ROBOTICS.md)
- [Release process](docs/RELEASE.md) · [Report envelope](docs/REPORT_ENVELOPE.md)
- [Reaper integration](docs/REAPER_INTEGRATION.md) · [Shared ecosystem standards](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md)

## Security and contribution

Treat imported profiles and source files as untrusted input. Keep analysis bounded and deterministic. Do not add hidden network activity, privileged hardware changes, automatic tool installation or firmware/device writes.

Read [CONTRIBUTING.md](CONTRIBUTING.md) before proposing changes. Report security issues according to [SECURITY.md](SECURITY.md). This repository is licensed under [MIT](LICENSE).

---
<p align="center"><sub>Pytyliki · README review 2026-11-27 UTC</sub></p>
