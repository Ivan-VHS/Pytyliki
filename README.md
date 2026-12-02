# Pytyliki — Processor Engineering Workstation 0.7.0

Pytyliki is a native C11 desktop workstation for processor architecture discovery, instruction-set inventory, bounded micro-workload benchmarking, processor-source review, DSP datapath experiments and evidence-gated improvement planning. Windows builds include a native Win32 GUI; Windows and Linux builds include the CLI.

## Processor engineering modules

- **Architecture inventory:** CPU vendor, family/model, brand string, architecture, logical topology, OS-reported memory and selected ISA capability flags.
- **Execution workload lab:** deterministic integer dependency chains, bounded memory traversal and matrix arithmetic, with timing and integrity checks.
- **Processor implementation review:** read-only source inspection for CPUID use, timestamp counters, SIMD intrinsics, vector widths, cache prefetch, atomics, memory fences, volatile accesses, non-temporal stores, alignment and inline assembly.
- **DSP datapath laboratory:** bounded sample-vector workloads for filter, compressor, saturation, gain and numerical metering. PCM16 WAV is retained strictly as a portable test-vector container.
- **Recursive improvement engine:** a deterministic 20-row capability catalogue and a gated lifecycle from observation through verification, human review, integration and meta-improvement.

## Recursive improvement engine

Run `pytyliki --improvement-plan` to print the 20 capability rows. Each row combines an engineering transformation, an optimization activity and an automation direction.

**Engineering standard:** [Unified Engineering Standard](docs/UNIFIED_ENGINEERING_STANDARD.md) — shared rules for portability, modularity, stable interfaces, evidence and safe integration.

**Read this in:** [English](README.md) · [Русский](README.ru.md) · [Українська](README.uk.md) · [简体中文](README.zh-CN.md)

`observe -> diagnose -> propose -> implement -> verify -> evaluate -> review -> integrate -> learn -> improve-engine`.

The default target is **666,666 complete evidence-gated cycles**. Each cycle requires evidence for every phase and explicit human approval before integration. The state machine counts verified workflow iterations; it does not automatically execute 666,666 builds, rewrite source files, push commits, or merge pull requests. The requested **66,666,666×** factor is an aspirational goal, not a mathematical guarantee or measured benchmark. Regressions, missing evidence and failed tests stop progress. See [the engine specification](docs/recursive-processor-improvement.md).

> Native C11 workstation for processor discovery, bounded benchmarking, read-only source review and local audio/DSP experiments.

    pytyliki --profile --suite
    pytyliki --capabilities
    pytyliki --improvement-plan
    pytyliki --review-processor path/to/processor_kernel.c
    pytyliki --json processor-report.json
    pytyliki --tone-out datapath-vector.wav --frequency 440 --seconds 3
    pytyliki --audio-info input-vector.wav
    pytyliki --process-wav input-vector.wav output-vector.wav --lowpass 5000 --compress -12 4 --saturate 1.8 --gain -1

- CPU/ISA discovery, memory information and bounded processor benchmarks.
- Read-only source scanner and JSON reports.
- PCM16 WAV tools, tone generation and local DSP processing.
- Native Win32 GUI; CLI on Windows and Linux.
- Evidence-gated 20-capability improvement engine, 12 advisory hardware rules, deny-by-default policy and C11/C23 pipeline plan.

The scanner never executes or rewrites source. ISA flags alone do not establish safe instruction eligibility. The HyperFusion engine coordinates six bounded analysis modules; its readiness score is heuristic, not a measured speedup.

## 🧬 HyperFusion six-module coordinator

Run `pytyliki --evolve --evolution-rounds 8` to evaluate six bounded analysis modules and all 36 directed pair interactions per round. Readiness and synergy are heuristic planning indicators, not measured speedups. The promotion gate stays held until independently verified CI evidence is supplied. HyperFusion does not rewrite source files or merge branches.

## 🚀 20 × 3 Evolution Protocol

`Concreo`, `Pyemont`, `Bollo`, `JJ-HH`, `PenWhite` and `Serious Serious` operate as one C11 evaluation pipeline. Each round invokes all six modules and evaluates all 36 directed module pairs (including self-checks). Every pair multiplies the two module scores and applies a compatibility weight; the products accumulate into a cross-module synergy score. Repeated rounds use diminishing-return scoring and stop at convergence or the configured cap.

- **Concreo:** architecture and source-review readiness.
- **Pyemont:** bounded transformation planning (no automatic source rewrite).
- **Bollo:** benchmark and memory evidence assessment.
- **JJ-HH:** cross-validation against test and scan evidence.
- **PenWhite:** per-round trace accounting.
- **Serious Serious:** final promotion gate; test success and known architecture are required.

Run `pytyliki --evolve --evolution-rounds 8`. The CLI deliberately keeps the promotion gate closed because it cannot independently certify that CI passed. The reported readiness/synergy values are planning indicators, not proof of faster hardware or modified processor silicon.

# Export the current diagnostic report
pytyliki --profile --benchmark --json report.json

On Windows, CMake also builds `pytyliki-gui.exe`.

## Processor-domain translation

| General concept | Processor engineering function |
|---|---|
| **Processor lab** | Inspect CPU identity, logical processors, memory and usable ISA capabilities |
| **Benchmark suite** | Run bounded processor, memory and matrix workloads for local comparison |
| **Source review** | Scan supported source files without executing or rewriting them; export JSON reports |
| **Audio / DSP** | Read and write PCM16 WAV, generate test tones, process audio and inspect levels |
| **Windows desktop** | Use the native Win32 GUI for processor scans, source review and audio controls |
| **Engineering catalogue** | Explore improvement classifications, advisory hardware rules and reference plans |
| **Metric Lab** | Compare n-dimensional vectors, orthogonality, quadratic forms and geometric models from a dedicated CLI |\n| **Embedded C** | Inspect seven host, MCU and virtual-ISA profiles; run bounded advisory source checks through C11 and C ABI APIs |
| **Memory kernel** | Typed zero-copy views, bounded arenas with rewind checkpoints and fixed-block pools |
| **Verification** | Build with CMake and run CTest on Windows and Linux |

## Safety and evidence contract

- CPU discovery uses documented read-only OS queries and CPUID.
- ISA flags are informational. AVX-family flags do not establish OS vector-state readiness.
- Benchmarks have fixed workload and allocation limits and run without privileged access.
- Source review reads text only. It does not compile, link, execute, load or rewrite inspected code.
- DSP vectors are bounded local test data; there is no microphone capture, device control or network transfer.
- No BIOS/UEFI, firmware, microcode, voltage, clock, power-limit, kernel or driver writes are performed.
- Improvement proposals require deterministic tests, review and explicit human authorization. The engine cannot approve or merge its own changes, weaken tests or bypass branch protection.
- Results are advisory, not silicon certification or performance guarantees.

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), [docs/ROADMAP.md](docs/ROADMAP.md), and [docs/THREAD_CONTEXT.md](docs/THREAD_CONTEXT.md).

- `src/core.c`, `src/core.h` — CPU identity, bounded baseline benchmark, processor-source review and JSON output.
- `src/processor.c`, `src/processor.h` — architecture/ISA inventory and execution workload suite.
- `src/dsp.c`, `src/dsp.h` — bounded DSP datapath test-vector operations.
- `src/improvement.c`, `src/improvement.h` — 20-capability catalogue and evidence-gated evolution lifecycle.
- `src/win_gui.c` — native Windows engineering workstation UI.
- `src/cli.c` — cross-platform command-line interface.
- `tests/test_core.c`, `tests/test_improvement.c` — core and improvement-engine tests.
- `.github/workflows/ci.yml` — Windows/Linux build and test matrix.

- Static analysis is read-only. It does not compile, link, load, or execute inspected input.
- The benchmark runs in the current process and is capped at 500,000,000 iterations.
- No overclocking, BIOS/UEFI writes, firmware flashing, microcode writes, voltage/frequency changes, or privileged hardware operations are implemented.
- The local policy layer is an application-level guard, not a replacement for GitHub repository permissions or operating-system security.
- The C11/C23 pipeline is currently a reference plan. No general-purpose parser, IR lowering, or automatic transpiler is claimed.
- Clinical entries are workflow metadata templates only. They contain no diagnostic or treatment logic and require approved source documents and qualified clinical validation before deployment.
- Recommendations and static findings are advisory; a human remains responsible for review and approval.

- `src/core.c/.h` — CPU profile, benchmark, scanner, JSON report.
- `src/processor.c/.h` — architecture/ISA inventory and processor suite.
- `src/evolution.c/.h` — six-module HyperFusion coordinator and 36-edge interaction matrix.
- `src/dsp.c/.h` — bounded WAV I/O and DSP.
- `src/win_gui.c` — native Windows UI.
- `src/cli.c` — cross-platform CLI.
- `tests/test_core.c` — core, processor and DSP tests.
- `tests/test_evolution.c` — module interaction, convergence bounds and promotion-gate tests.
- `.github/workflows/ci.yml` — Windows/Linux build and test matrix.

## ⚙️ Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

Windows builds also provide `pytyliki-gui.exe`.

## 🗺️ Roadmap

- [x] Native C11 core, CLI and Windows desktop UI
- [x] CPU discovery, bounded benchmarks and source review
- [x] Local PCM16 DSP and Windows/Linux CI
- [ ] Expanded profiling and benchmark history
- [x] Bounded six-module HyperFusion orchestration and pairwise interaction engine
- [ ] Reproducible source optimization/refactoring tools
- [ ] Guarded branch, PR and release automation
- [ ] Cross-architecture transpilation and RTL/FPGA
- [ ] Desktop diagnostics and optimization dashboards

## 🛡️ Safety

CPU discovery is read-only. Pytyliki does **not** modify firmware, microcode, voltage, clocks, power limits, kernels or drivers. Benchmarks are advisory. Physical hardware synthesis requires dedicated tools and validation.

# Inspect the 33-function blockchain and processor systems lab
./build/pytyliki --systems-lab

# Run the orthogonal metric demo
./build/pytyliki-metrics --demo

---

<p align="center">

### 🔵 ENGINEER WITH PRECISION · 🔴 EVOLVE WITH PURPOSE

**「爱是理解，是陪伴，也是彼此成就。」**

Pytyliki now includes a 66-slot capability catalogue spanning modern native languages, formally verified languages, embedded targets, historical systems languages and experimental compiler tracks. The repeated Clay and Nimrod/early-Nim positions are retained as explicit aliases. This is a discovery and routing aid, not a claim that Pytyliki is transpiled into all 66 languages.

```bash
python tools/systems_languages.py --verify
python tools/systems_languages.py --profile pytyliki
python tools/systems_languages.py --profile pytyliki --available-only
python tools/systems_languages.py --tag formal-verification,embedded --json
```

The probe only resolves candidate executable names on `PATH`; it never runs compilers, installs packages, loads native code or changes the machine.

## Quantum Contour Syntax (QCS)

Pytyliki includes a native C11 QCS lexer, frame-aware parser, compact parent-index AST and inspection CLI. It is designed to validate the shared hardware-domain notation used by Reaper.

```bash
./build/pytyliki-qcs check examples/qcs_irq.qcs
./build/pytyliki-qcs tokens examples/qcs_irq.qcs
./build/pytyliki-qcs ast examples/qcs_irq.qcs
```

The current native layer validates frame boundaries, registered domains, state markers, nested delimiters and flow-token placement. It is a syntax/inspection frontend, not a full Swift-like compiler, formal verifier or physical hardware controller. See [QCS native frontend](docs/QCS_NATIVE.md).

## Engineering capabilities

- **Processor inventory:** CPU vendor/model, architecture, logical processor count, memory and ISA flags. AVX-family usability includes operating-system vector-state checks.
- **Bounded measurements:** repeatable local workloads for processor, memory and matrix paths. Scores are workload- and platform-dependent, not certification.
- **Memory kernel:** typed strided views, overflow-checked slices, bounded arena allocation with actual-address alignment, mark/rewind, high-water telemetry, custom allocator callbacks and caller-owned fixed-block pools. The pool allocator skips fully occupied bitmap bytes and preserves deterministic first-fit allocation. See [the memory contract](docs/MEMORY_ARENA.md).
- **Embedded C profiles:** host C11, AVR ATmega328P, ARM Cortex-M0, RISC-V32 IMAC, MSP430G2553, Xtensa ESP32 and WASI metadata; a 1 MiB-bounded lexical source review highlights heap, blocking, register-oriented and host-I/O patterns. This does not compile, execute, flash or modify hardware. See [Embedded C integration](docs/EMBEDDED_C.md).\n- **Orthogonal Metric Engine:** C11 APIs for n-dimensional norms/distances, dot products, orthogonality, quadratic forms, law of cosines, Parseval energy, spherical/hyperbolic right triangles, Minkowski intervals, de Gua areas and uncorrelated variance composition. See [the metric engine](docs/ORTHOGONAL_METRIC_ENGINE.md).
- **Static source diagnostics:** review supported source files and produce findings without running or modifying the files.
- **PCM16 audio tools:** WAV import/export, test-tone generation, low-pass, compressor, soft saturation, gain and level metering.
- **Syntax-pie:** a deterministic 20-layer catalogue linking function verbs and syntax abstractions; it is a lookup catalogue, not a general-purpose parser.
- **QCS frontend:** native frame-aware lexer/parser, AST inspection CLI and a registered 65-domain hardware vocabulary shared with Reaper.
- **Improvement matrix:** 20 engineering, 20 optimization and 20 automation classifications, displayed by `--improvement-plan`.
- **HyperFusion:** six bounded analysis modules and 36 directed pair interactions per round. Readiness and synergy are heuristic planning indicators, not measured speedups.
- **APSIA 2.0:** a language-routing planner with target-availability and FFI-cost gates. It proposes routes; it does not compile or execute the selected language module.
- **Hardware rules:** 12 implemented advisory rules; other catalogue identifiers are reserved. Findings are prompts for engineering review, not hardware certification.
- **Reference pipeline:** a C11/C23 planning model, not a production transpiler.

- **Blockchain and processor systems lab:** 33 C APIs for Merkle proofs, EVM selector extraction, trace analysis, isolated fork simulation, SPSC queues, modular arithmetic and CPU optimization planning. ZK, chain relays, cryptographic verification and FPGA synthesis require explicit adapters; physical CPU/firmware controls remain read-only. See [the systems lab contract](docs/BLOCKCHAIN_CPU_SYSTEMS_LAB.md).

## CI, quality and safety

The GitHub Actions workflow builds and tests on **Ubuntu and Windows**. A separate Linux job runs the test suite with AddressSanitizer and UndefinedBehaviorSanitizer. CMake/CTest results are the source of truth for a given commit.

Pytyliki follows explicit local-operation boundaries:

- Processor discovery is read-only. No firmware, BIOS/UEFI, microcode, clock, voltage, power-limit, kernel, driver or device-register writes are performed.
- Source review does not execute or rewrite scanned files.
- Benchmarks are bounded and depend on hardware, operating system, compiler and workload; no speedup is promised.
- Advisory scores and planning catalogues are not hardware certification or proof of autonomous optimization.
- Local audio processing operates on bounded PCM16 WAV buffers.

## Compatibility

| Item | Current scope |
|---|---|
| Implementation | ISO C11 |
| Validated CI platforms | Windows and Linux |
| Desktop interface | Native Win32 GUI on Windows |
| Data formats | JSON reports; PCM16 WAV audio |
| Build and tests | CMake + CTest |
| Not claimed | macOS support, guaranteed ARM64/x86_64 performance, production RTL/FPGA synthesis or an autonomous source transformer |

## Documentation

- [Embedded C integration](docs/EMBEDDED_C.md)\n- [Architecture](docs/ARCHITECTURE.md)
- [14-target systems architecture atlas](docs/SYSTEMS_LANGUAGE_ARCHITECTURE_ATLAS.md)
- [C11 compute kernel: memory, metrics and operation registry](docs/COMPUTE_KERNEL.md)
- [Memory views, arenas and pools](docs/MEMORY_ARENA.md)
- [APSIA 2.0 routing design](docs/APSIA_2.0.md)
- [Hardware rule engine](docs/HARDWARE_RULE_ENGINE.md)
- [Processor taxonomy](docs/PROCESSOR_TAXONOMY.md)
- [Platform validation policy](docs/PLATFORM_VALIDATION_POLICY.md)
- [Recursive evolution model](docs/RECURSIVE_EVOLUTION.md)
- [Quality audit](docs/QUALITY_AUDIT_0.7.1.md)
- [Orthogonal metric engine](docs/ORTHOGONAL_METRIC_ENGINE.md)
- [C11 memory arena](docs/MEMORY_ARENA.md)


## Native desktop application

Pytyliki already contains a native **Win32 workstation GUI**. The Windows x64 package includes:
- `pytyliki-gui.exe` — desktop interface for processor inventory, source review and PCM16/DSP tools.
- `pytyliki.exe` — command-line workstation.
- `pytyliki-apsia.exe` — APSIA routing tool.

- [Windows x64 Releases](https://github.com/Ivan-VHS/Pytyliki/releases)
- [Desktop build workflow and CI artifacts](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
- [Latest workflow runs](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml?query=branch%3Amain)

A successful run uploads `Pytyliki-windows-x64.zip`; a `v*` tag publishes the same archive as a GitHub Release. The GUI is Windows-only; Linux CI continues to validate the portable C11 core and CLI.


## License

Released under the [MIT License](LICENSE).


## Project ecosystem

This repository is part of a federation of three independent projects. Reaper owns the language, runtime and orchestration; OPlague owns read-only Windows device inventory and driver-package inspection; Pytyliki owns the C11 processor, memory and numerical core. See the [3 × 3 federation matrix](https://github.com/Ivan-VHS/Reaper/blob/main/docs/PROJECT_FEDERATION_MATRIX.md) for the 3 × 3 cross-product, implemented interfaces, data directions and safety boundaries.

- [Reaper — language and orchestration] (https://github.com/Ivan-VHS/Reaper/blob/main/README.md) · [integration contract](https://github.com/Ivan-VHS/Reaper/blob/main/docs/FEDERATED_INTEGRATION.md)
- [OPlague — device and driver inspection] (https://github.com/Ivan-VHS/OPlague/blob/main/README.md) · [integration contract](https://github.com/Ivan-VHS/OPlague/blob/main/docs/FEDERATED_INTEGRATION.md)
- [Pytyliki — C11 processor core] (https://github.com/Ivan-VHS/Pytyliki/blob/main/README.md) · [integration contract](https://github.com/Ivan-VHS/Pytyliki/blob/main/docs/FEDERATED_INTEGRATION.md)
