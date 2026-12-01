# Pytyliki

**Know your machine. Measure it carefully. Keep every result explainable.**

Pytyliki is a local processor-systems workstation built around a focused C11 core. It brings hardware discovery, repeatable CPU and memory measurements, source diagnostics and numerical tools into one deliberate workspace—so you can move beyond a spec sheet and work with evidence from the machine in front of you.

From instruction-set availability to bounded matrix workloads, Pytyliki turns low-level system details into structured results you can inspect, compare and use in your own tools.


## 🧸 Kids’ Corner

**What is this?** Pytyliki is a careful helper for looking at a computer’s processor and memory, then running small, limited tests.

**How do I use it?** Start with **Build and verify** above. Ask a grown-up or maintainer to help with the first build, then use only the commands listed there.

**Remember:** It looks and measures; it does not change CPU settings, install drivers, flash firmware, or reconfigure devices. One benchmark is one small race, not a promise about every computer.

**Little dictionary:** CPU = the computer’s calculator; RAM = its work desk; read-only = look, do not change.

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

**Requirements:** CMake 3.16+, a C11 compiler (MSVC, GCC or Clang) and Git. The Win32 desktop application is built on Windows; the core and CLI support Windows and Linux.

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
~~~

For GCC and Clang, enable AddressSanitizer and UndefinedBehaviorSanitizer with -DPYTYLIKI_ENABLE_SANITIZERS=ON.

## Explore the toolkit

[Feature overview](docs/FEATURES.md) · [Architecture](docs/ARCHITECTURE.md) · [Benchmark statistics](docs/BENCHMARK_STATISTICS.md) · [Embedded C workbench](docs/EMBEDDED_C.md) · [QCS inspection](docs/QCS_NATIVE.md) · [Documentation index](docs/README.md)

For native integration, see [Reaper integration](docs/REAPER_INTEGRATION.md), the [report envelope](docs/REPORT_ENVELOPE.md) and the [low-level engineering rules](docs/PYTYLIKI_LOW_LEVEL_100_RULES.md).

## Engineering principles

Local by default. Bounded by design. Explicit at every hardware boundary. No hidden network activity, automatic tool installation, privileged device changes or firmware writes.

Read [CONTRIBUTING.md](CONTRIBUTING.md) before proposing changes. Security reports belong in [SECURITY.md](SECURITY.md). Pytyliki is distributed under the [MIT License](LICENSE).
