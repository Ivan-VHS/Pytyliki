# Pytyliki

**Know your machine. Measure it carefully. Keep every result explainable.**

Pytyliki is a local processor-systems workstation built around a focused C11 core. It brings hardware discovery, repeatable CPU and memory measurements, source diagnostics and numerical tools into one deliberate workspace—so you can move beyond a spec sheet and work with evidence from the machine in front of you.

From instruction-set availability to bounded matrix workloads, Pytyliki turns low-level system details into structured results you can inspect, compare and use in your own tools.

[English](README.md) · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

## A clearer picture of the machine

- **Processor intelligence.** Inspect CPU topology, usable instruction-set features, memory information and operating-system vector-state support.
- **Repeatable measurements.** Run bounded CPU, memory and matrix workloads with explicit limits and structured output.
- **Source diagnostics.** Analyze source text and validate QCS syntax without executing or rewriting the inspected program.
- **Numerical building blocks.** Use native C11 operations for vectors, distances, geometry and quadratic forms.
- **Memory primitives.** Work with typed views, overflow-checked slices, bounded arenas, rewind checkpoints and fixed-block pools.
- **Native interoperability.** Connect through a versioned C ABI with caller-owned buffers and explicit library selection.
- **Embedded workbench.** Explore MCU profiles and simulated MMIO; the C11 virtual programmer models sector erase, page writes, protected regions and read-back verification without accessing physical hardware.
- **Hardware contracts.** Study bounded RAM/MMIO regions, target descriptors, fenced access, clock and power requests, and fixed-capacity interrupt dispatch through a test backend.

## Built for controlled investigation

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
./build/pytyliki-godra examples/godra_nijenhuis.gdr
./build/pytyliki-godra --check-exchange model.gdx
~~~

For GCC and Clang, enable AddressSanitizer and UndefinedBehaviorSanitizer with -DPYTYLIKI_ENABLE_SANITIZERS=ON.

## Explore the toolkit

[Feature overview](docs/FEATURES.md) · [Architecture](docs/ARCHITECTURE.md) · [Benchmark statistics](docs/BENCHMARK_STATISTICS.md) · [Embedded C workbench](docs/EMBEDDED_C.md) · [QCS inspection](docs/QCS_NATIVE.md) · [Documentation index](docs/README.md)

For native integration, see [Reaper integration](docs/REAPER_INTEGRATION.md), the current [report envelope](docs/REPORT_ENVELOPE.md) and the [security and trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md). Proposed future interfaces are documented in the [Reaper native execution target v1](docs/REAPER_NATIVE_EXECUTION_TARGET_V1.md) and [Reaper Stream Native Primitives v1](docs/REAPER_STREAM_NATIVE_PRIMITIVES_V1.md); both remain specified, not shipped.

## Engineering principles

Local by default. Bounded by design. Explicit at every hardware boundary. No hidden network activity, automatic tool installation, privileged device changes or firmware writes.

Read [CONTRIBUTING.md](CONTRIBUTING.md) before proposing changes. Security reports belong in [SECURITY.md](SECURITY.md). Pytyliki is distributed under the [MIT License](LICENSE).
