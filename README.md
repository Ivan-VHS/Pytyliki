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

- **Processor inventory:** CPU identity, architecture, logical topology, memory and ISA capabilities. AVX-family usability includes OS-managed XCR0 state checks.
- **Bounded benchmark suite:** processor, memory and matrix workloads with timing and integrity checks. Results are local comparisons, not hardware certification.
- **Static source review:** inspect supported source files and export findings without compiling, executing or rewriting them. Report export, sharing and telemetry actions have separate consent-aware role gates.
- **Audio / DSP:** PCM16 WAV import/export, test-tone generation, low-pass filtering, compression, saturation, gain and metering.
- **Division and workload planning:** checked Euclidean arithmetic, exact-divisibility queries, bounded balanced partitions, worker recommendations and exact weighted allocation.
- **Memory kernel:** typed views, overflow-checked slices, bounded arenas, rewind checkpoints, telemetry and fixed-block pools.
- **TRACE measurement provenance:** bounded C11 records preserve metric, unit, context, source digest, exact sampling window, sample count and declared uncertainty. Comparisons reject incompatible contexts instead of blending them ([design](docs/TRACE_MEASUREMENT_PROVENANCE.md)).
- **Metric engine:** vector norms, distances, orthogonality, weighted quadratic forms, geometry and variance operations.
- **Embedded C workbench:** reference MCU profiles, FLASH/SRAM budgeting, masked simulated MMIO and starter generation. It is not a physical register mapper or firmware flasher.
- **Engineering catalogue:** 66 systems-language capability entries, 14 CPU/MCU/virtual-ISA profiles, APSIA routing and a 33-function processor/blockchain systems lab.
- **Interop:** versioned Pytyliki C ABI v1 for native consumers.
- **QCS frontend:** native C11 lexer, frame-aware parser, compact AST and CLI for domain/frame validation; syntax inspection only, not compilation or hardware control ([spec](docs/QCS_NATIVE.md)).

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
| **Division and workload planner** | Check Euclidean quotient/remainder, apportion integer totals, and produce bounded balanced work partitions |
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
# Read-only processor profile
./build/pytyliki --profile

# Bounded integer, memory and matrix suite
./build/pytyliki --suite

# Inspect the improvement catalogue
./build/pytyliki --improvement-plan

# Checked Euclidean division: -17 = (-4 × 5) + 3
./build/pytyliki --divide -17 5

# Balanced, bounded work partition plan (planning only)
./build/pytyliki --partition 10000 8 256

# Recommend partitions from the detected logical-processor count
./build/pytyliki --partition-auto 10000 256

# Generate a local 48 kHz PCM16 WAV test tone
./build/pytyliki --tone-out test-tone.wav --frequency 440 --seconds 3

# Write a machine-readable local report
./build/pytyliki --json report.json

# Checked Euclidean division and bounded workload planning
./build/pytyliki --divide -17 5
./build/pytyliki --partition 10000 8 256
./build/pytyliki --partition-auto 10000 256
```

The probe only resolves candidate executable names on `PATH`; it never runs compilers, installs packages, loads native code or changes the machine.

## Division and workload planning

The division module is available through `--divide`, `--partition` and `--partition-auto`. Euclidean division rejects zero divisors and signed overflow. Partition planning validates worker counts, caps the number of partitions, and preserves every item exactly once. `MIN_GRAIN` is an advisory minimum work size; the planner does not create threads or modify CPU affinity. Weighted allocation preserves the requested integer total and rejects inputs outside its arithmetic bounds.

## Evolution and project scope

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

[TRACE measurement provenance](docs/TRACE_MEASUREMENT_PROVENANCE.md)
[Division and partitioning engine](docs/DIVISION_ENGINE.md)

[Human-first governance](docs/HUMAN_FIRST_GOVERNANCE.md) · [UI/UX system](docs/UI_UX_SYSTEM.md) · [Architecture](docs/ARCHITECTURE.md) · [Memory kernel](docs/MEMORY_ARENA.md) · [Embedded C](docs/EMBEDDED_C.md) · [Systems-language atlas](docs/SYSTEMS_LANGUAGE_ARCHITECTURE_ATLAS.md) · [Unified engineering standard](docs/UNIFIED_ENGINEERING_STANDARD.md)


[Doctrine references](docs/HUMAN_FIRST_GOVERNANCE.md) · [Anatidae design system](docs/ANATIDAE_DESKTOP_DESIGN_SYSTEM.md) · [UI/UX architecture](docs/UI_UX_ARCHITECTURE.md) · [12 animation principles](docs/DISNEY_MOTION_SYSTEM.md) · [Clinical safety architecture](docs/clinical-safety-architecture.md) · [Project contract](docs/UNIFIED_PROJECT_CONTRACT.md)
[Windows releases](https://github.com/Ivan-VHS/Pytyliki/releases) · [Desktop build workflow](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)

## Anatidae engineering doctrine

- **Human-first and consent-aware:** discovery, analysis and export stay distinct; report export, sharing and telemetry use separate consent-aware role gates.
- **Bounded and safe by default:** validate inputs, overflow, slice bounds and workload limits. Processor discovery and source review remain read-only; no BIOS/UEFI, firmware, microcode, driver or device-register writes are performed. Simulation is labelled.
- **Accessible workstation UX:** coherent design tokens, clear hierarchy, keyboard operation, visible focus, sufficient contrast, localization and reduced-motion accommodation.
- **Purposeful motion:** animation supports state and feedback; it never replaces readable status or becomes a requirement for completing a task.
- **Evidence-led claims:** distinguish implemented modules from reference profiles, simulations and advisory scores. Source and tests define the actual capability boundary.

This is the project's design baseline, not a claim that every proposed doctrine item is already implemented.

## Documentation governance

[Documentation control](docs/DOCUMENTATION_CONTROL.md) defines the normative rules for public claims, evidence, privacy and integrations.

## Low-level language ecosystem

The [66-entry low-level language and systems-tooling encyclopedia](docs/LOW_LEVEL_LANGUAGES.ru.md) documents FFI, generated-code, WebAssembly, GPU/FPGA, JIT and formal-verification integration patterns. Its Pytyliki profile keeps C11 as the baseline and APSIA as an advisory router; it does not add optional compilers or execute foreign modules.

## License

Released under the [MIT License](LICENSE).

UI motion and accessibility: [12 animation principles](docs/DISNEY_MOTION_SYSTEM.md).


## Quality and commercial readiness

The 20 × 3 matrix combines product quality, operational discipline and commercial governance with traceable repository evidence. Run **python tools/quality_commercial.py** or add **--format json**. Its scores do not imply hardware certification, market validation, revenue or profitability. See [the quality-commercial standard](docs/QUALITY_COMMERCIAL_STANDARD.md).


The readiness report also prints a prioritized commercial action plan. Open items stay explicit: license review, support ownership, release delivery, user validation, cost measurement and any future pricing decision. No revenue, profit or market-fit claim is inferred.

## Market development and positioning

The [market-development standard](docs/MARKET_DEVELOPMENT_STANDARD.md) and [versioned profile](market-development.v1.json) define audience segments, evidence-backed positioning, promotion channels, commercialization gates and privacy-respecting measurement. They do not imply market demand, sales or profitability.

## Improvement and conflict resolution

The [20-control improvement, dissonance, and conflict standard](docs/IMPROVEMENT_CONFLICT_STANDARD.md) turns inconsistencies into evidence-led, testable improvements while preserving Pytyliki's read-only hardware and bounded-workload boundaries. Run `python tools/improvement_conflict.py` to validate the machine-readable register. This validates the governance contract; it is not a source-code scanner and does not claim unassessed controls are resolved.

## Four-project federation

The shared [OCTA-8 project matrix](https://github.com/Ivan-VHS/Reaper/blob/main/docs/PROJECT_FEDERATION_MATRIX.md) documents the implemented pairings and explicit not-applicable boundaries across Reaper, Pytyliki, OPlague and VentuSample. OPlague remains a read-only device/driver diagnostics product and is not coupled to audio generation.

## Correction and defect coverage

The **20 × 3 correction / coverage / defect matrix** preserves all supplied terms and maps them to project-specific targets, acceptance criteria and repository-local evidence. Run `python tools/quality_remediation.py` or add `--format json`; the focused regression suite runs in CI. Evidence-path presence is a traceability check, not proof that behavior is correct or that all defects are gone. See [the remediation standard](docs/QUALITY_REMEDIATION_STANDARD.md).

The repeated term «Исчерпывающесть» is intentionally retained in rows 5 and 18 as supplied; the matrix preserves the original vocabulary rather than silently normalizing it.
