# Feature matrix

| Area | Scope | Boundary |
|---|---|---|
| CPU | identity, topology, memory, ISA/XCR0 | read-only |
| PTFR | periodic fault correlation, CSV import, bounded recovery plans | task recovery stays within application-owned workers |
| RAS providers | WHEA-Logger events and Linux EDAC CE/UE counter deltas | read-only; system-wide evidence, no inferred worker attribution |
| RAS evidence journal | 128-entry bounded ring, deduplication, atomic snapshot checkpoint | caller-selected local file; CRC integrity, no hardware writes |
| Thread placement | reversible current-thread affinity / CPU Set selection | explicit consent; no global CPU offlining |
| Benchmarks | CPU, memory, matrices, partitioning | bounded local tests |
| Source review | static diagnostics | no compile/run/rewrite |
| DSP | PCM16 WAV, filter, compression, saturation | local buffers |
| Memory | typed views, checked slices, arenas, pools | fixed limits |
| Metrics/TRACE | norms, distances, provenance, variance | context-checked |
| Embedded C | MCU profiles, FLASH/SRAM, masked MMIO | simulation |
| MOS model | N/P MOS switch connectivity and rail-state resolution | ideal switch-level model; no analog solver or hardware access |
| QCS | lexer, parser, AST | syntax-only |
| Processor languages | 66 unique assembly, systems, VM/IR and HDL profiles; detect, bounded inspection, target checks and argv planning | static; no tool execution |
| ABI | versioned C ABI v1 | explicit load |
| Neural models | dense feed-forward inference, contract checks, opt-in SGD, batch execution | fixed C11 bounds; no GPU, network transport or distributed training |

Catalogues: 66 unique processor-language profiles, 14 processor profiles and 33 systems-lab functions. Counts are inventory, not compiler coverage or certification.
