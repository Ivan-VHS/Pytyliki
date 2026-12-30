# Feature matrix

| Area | Scope | Boundary |
|---|---|---|
| CPU | identity, topology, memory, ISA/XCR0 | host discovery plus reversible calling-thread affinity |
| Software GPU | SIMD F32 vector add, parallel matrix multiply, RGBA8 triangle rasterization with depth test/write and alpha blending | CPU process-memory fallback; bounded caller-owned buffers; host callbacks are not CUDA kernels |
| CPU parallel runtime | bounded per-command worker dispatch across Windows threads / POSIX threads; runtime SSE2/AVX2/NEON feature reporting | No persistent background worker pool yet; callbacks must obey thread-safety requirements |
| CUDA CPU compatibility | bounded host allocations, checked host/device-style copies, 1D host callback launches | Compatibility subset only; allocations are system RAM and PTX/device kernels are not executed |
| CUDA Driver API | optional NVIDIA device/context, VRAM allocation/copy, PTX module load and named kernel launch | Requires matching NVIDIA driver and CUDA Toolkit Driver API; optional build and device qualification |
| Vulkan provider | optional physical-device/memory-heap inspection, logical device, device-local buffers and staging transfers | Requires Vulkan SDK/loader and a compatible device; CPU Vulkan implementations are identified as software |
| Direct3D 12 provider | optional hardware adapter or WARP device, committed buffers, staging transfers and DXGI local memory budget query | Windows-only; WARP is software; full graphics/compute PSO and swapchain path remains incomplete |
| GPU backend probe | read-only JSON inventory of CPU features and compiled/available native providers | Discovery evidence only; no device tuning, driver installation or memory reservation |
| PTFR | periodic fault correlation, CSV import, bounded recovery plans | task recovery stays within application-owned workers |
| RAS providers | WHEA-Logger events and Linux EDAC CE/UE counter deltas | event evidence; no inferred worker attribution or automatic remediation |
| RAS evidence journal | 128-entry bounded ring, deduplication, atomic snapshot checkpoint | caller-selected local file; CRC integrity, no hardware writes |
| Thread placement | reversible current-thread affinity / CPU Set selection | explicit consent; no global CPU offlining |
| Benchmarks | CPU, memory, matrices, partitioning | bounded local workloads; results are host/run-specific |
| Host hardware qualification | Live CPU profile, active CPU/matrix workload, process-heap write/readback verification, optional leased current-thread affinity | writes only private heap memory; affinity is restored; no physical-device, MMIO, DMA, firmware or MSR writes |
| Native Pytyliki compiler | bounded pure-scalar x86_64 backend; SysV/Win64, raw/ELF64/COFF64, optional IBT | experimental / partial; one basic block, spill-only frame, no calls, CFG lowering, emitted relocations, unwind metadata or self-hosting |
| Source review | static diagnostics | no compile/run/rewrite |
| Pytyliki Core source frontend | Bounded function-first `.ptl` parser, explicit signatures, fixed source types, effect propagation, acyclic calls, atomic-order rules, constant bit-range checks, bounded compile-time values and signed literal range validation | Bootstrap checker only; no control-flow compiler, object generation, source execution, or native backend |
| Audio DSP | Migrated to VentuSample | Pytyliki retains only the ownership and migration record |
| Memory | typed views, checked slices, arenas, pools | fixed limits |
| Metrics/TRACE | norms, distances, provenance, variance | context-checked |
| TRACE Ledger v1 | bounded append-only measurement history, duplicate/conflict checks and latest-pair comparison | caller-owned C11 memory; no polling or persistence |
| PFL | typed measurement dependencies, atomic generations, explain, watch cursor and readiness layers | bounded C11 core; no parser, polling or concurrent scheduler |
| Backend Runtime v1 | bounded caller-owned task slots, admission rejection, weighted priority/FIFO, cooperative yield, deadlines, cancellation and bounded shutdown | single-thread cooperative runtime; no parallel worker pool, network listener or implicit host I/O |
| Embedded C | MCU profiles, FLASH/SRAM, masked MMIO | simulation |
| Embedded C project management | Versioned project manifest, source editing, add/open project and target-profile import | Local project workspace; board facts remain user-supplied |
| Processor target descriptors | Open-ended architecture/ABI/word/address-width and memory-region profiles | JSON metadata only; import does not certify an ISA or physical target |
| Toolchain providers | GCC-compatible compiler setup and imported argv-template compiler/linker providers | External executable required; commands run without a shell |
| Embedded C build | Translation-unit compile, link artifact, build report, timeout and cancellation | Cross-toolchain correctness remains provider-specific; no device programming |
| Linker memory analysis | GNU-style map output sections, region pattern accounting, reserved bytes and overflow reporting | Other map dialects remain unknown until a parser/provider is added |
| Hardware syntax | C11 structural parser for twenty hardware construct families | syntax-only; no hardware access |
| SystemArray sigils | metadata-only operator registry | no operator execution |
| MOS model | N/P MOS switch topology and bounded state resolution | ideal switch model, not an analog solver |
| Capacitor reverse-current recovery | Source charge, load discharge and regenerative energy accounting with ESR, converter loss, current/voltage limits and hysteresis | Deterministic energy model only; no physical inverter, analog solver or device writes |
| Processor Fabric | typed processor graph, catalogue aggregation and advisory plans | deterministic; no processes spawned or hardware state changed |
| Low-level hardware contract | target descriptor, bounded memory map, capability-gated RAM/MMIO backend, IRQ registry | executable test backend; physical target adapters are separate platform work |
| QCS | lexer, parser, AST | syntax-only |
| Machine-language frameworks | Open-ended declarative registry contract; 20 versioned framework descriptors | planned; current frontend does not parse or execute framework invocations |
| ABI | versioned C ABI v1 | explicit load |
| Semantic Hardware Compiler | bounded .shw frontend, dimension/effect checks, typed Hardware IR, Reaper interchange, pure C17 subset | partial; MMIO is declarative IR only |
| Native Code Apparatus | versioned target-compilation request schema and backend maturity contract | contract-only; no assembly/object backend or physical device access |

Catalogues: 66 unique processor-language profiles, 14 processor profiles, 33 systems-lab functions and 512 cross-language backend operation candidates. Candidate counts are an inventory, not shipped runtime functions, compiler coverage or certification.
