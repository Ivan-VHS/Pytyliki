# Processor workstation architecture and safety contract

## Product boundary

1. **Core (core.c)** — portable CPU identity/topology and OS memory query, bounded integer benchmark, read-only heuristic source review, and JSON output.
2. **Processor (processor.c)** — architecture classification, selected ISA capability discovery, and three bounded workloads (integer dependency chain, memory traversal, compact matrix arithmetic).
3. **DSP (dsp.c)** — bounded in-memory audio buffer, PCM16 WAV import/export, tone generation, gain, one-pole low-pass, static-ratio compression, soft saturation, and signal metering.
4. **HyperFusion (evolution.c/.h)** — six cooperating analysis modules: Concreo, Pyemont, Bollo, JJ-HH, PenWhite and Serious Serious. Every bounded round executes all six modules and all 36 directed pair interactions, including self-checks. The coordinator records module scores, trace events, pair counts, convergence and a final promotion gate.
5. **Presentation** — native Win32 GUI on Windows (editable DSP controls, file dialogs, session log and JSON report export) and a cross-platform CLI.

## Product boundary

1. **Core** — processor identity, platform topology, bounded baseline execution benchmark, processor-source review and structured report output.
2. **Processor inventory** — architecture classification, vendor/family/model, selected ISA flags, OS memory inventory and logical processor topology.
3. **Execution lab** — bounded integer dependency, memory traversal and matrix workloads; timing and integrity checksum.
4. **Implementation review** — read-only inspection of CPUID, timestamp counters, SIMD intrinsics, vector types, prefetch hints, atomics, fences, volatile accesses, non-temporal stores, alignment and inline assembly.
5. **DSP datapath lab** — bounded numerical sample vectors processed by filter, compressor, saturation and gain kernels. PCM16 WAV is only an import/export test-vector envelope.
6. **Presentation** — native Win32 GUI and cross-platform CLI, both exposing the same local processor-engineering operations.

## 1. Runtime shape

- The presentation layer requests a processor snapshot; the core obtains OS topology and CPUID data where supported.
- The execution lab runs bounded workloads and reports elapsed time and checksums.
- The implementation reviewer reads selected source files as text and emits heuristic prompts for architecture-specific review.
- The DSP lab validates vector dimensions, sample rate, channel count and payload bounds before allocating test data. Kernels operate only on in-memory vectors.
- Reports contain measurements and explicit evidence limitations; missing telemetry is never invented.

## HyperFusion semantics

- Concreo scores architecture/source-review readiness; Pyemont creates transformation candidates, not rewritten files; Bollo evaluates available benchmark/memory evidence; JJ-HH checks the supplied test and scan evidence; PenWhite counts trace events; Serious Serious controls promotion.
- The 6×6 interaction matrix yields 36 directed edges per round. Each edge multiplies the source and destination module scores, applies a bounded compatibility coefficient, and contributes to the accumulated interaction-product total and synergy score. A caller-selected limit of 1–64 rounds prevents unbounded work; diminishing returns permit early convergence.
- Readiness and synergy scores are heuristic coordination metrics, not benchmark speedups, correctness proofs, or physical processor modifications.
- The CLI does not claim CI success; it leaves the promotion gate held because it cannot certify an external test run.

## Safety boundaries

- No privileged elevation, kernel driver, BIOS/UEFI, firmware, microcode, voltage, frequency, or power-limit writes.
- CPUID capability bits are reported as hardware facts only. The implementation does not dispatch AVX/AVX-512 instructions.
- The processor suite is capped at 100 million integer iterations, 64 MiB memory, and 32 memory passes.
- Audio duration is capped at 30 seconds for tone generation; the in-memory frame ceiling is 4.8 million; file import is capped at 32 MiB.
- Only PCM16 mono/stereo WAV at 8–192 kHz is accepted. Compressed WAV variants and other bit depths are rejected.
- The static scanner is heuristic and does not parse or execute code. Findings are review prompts, not vulnerability verdicts.
- No automatic source rewriting, remote code execution, code downloading, device capture, or background recording is implemented. HyperFusion currently plans and scores transformations; it does not modify source files or merge branches.

## Extension rules

New modules must declare: processor subsystem, required telemetry, supported architectures, workload limits, failure behavior, evidence quality, and whether the operation is read-only or simulated. Hardware-affecting actions remain out of scope unless a separately reviewed, vendor-documented and explicitly approved interface is designed.
