# Feature matrix

| Area | Scope | Boundary |
|---|---|---|
| CPU | identity, topology, memory, ISA/XCR0 | read-only discovery |
| PTFR | worker-fault cadence and bounded recovery plans | application-owned tasks only |
| Platform evidence | Windows WHEA log pull, Linux EDAC counter snapshots, SHA-256 ledger | no driver; unknown CPU attribution remains unknown |
| Worker affinity | reversible affinity lease for the calling thread | target must already be allowed by the OS |
| Benchmarks | CPU, memory, matrices, partitioning | bounded local tests |
| Source review | static diagnostics | no compile/run/rewrite |
| DSP | PCM16 WAV, filter, compression, saturation | local buffers |
| Memory | typed views, checked slices, arenas, pools | fixed limits |
| Metrics/TRACE | norms, distances, provenance, variance | context-checked |
| Embedded C | MCU profiles, FLASH/SRAM, masked MMIO | simulation |
| QCS | lexer, parser, AST | syntax-only |
| ABI | versioned C ABI v1 | explicit load |
| Neural models | dense feed-forward inference, contract checks, opt-in SGD, batch execution | fixed C11 bounds; no GPU, network transport or distributed training |

Catalogue: 66 language capabilities, 14 processor profiles, 33 systems-lab functions. Counts are inventory, not certification.
