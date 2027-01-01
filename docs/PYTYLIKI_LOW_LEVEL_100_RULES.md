# Pytyliki: 100 low-level engineering rules

**Contract:** `pytyliki.low-level-rules.v1`  
**Implementation:** C11 target/memory/bus/IRQ contract plus existing memory, lifecycle, transaction and trace foundations.  
**Status:** mixed, evidence-backed maturity; not all 100 are shipped features.

## Interpretation

The source list combines engineering goals with metaphors and physically impossible claims. A syscall is not a voltage change, source text cannot grant privilege, a branch is not quantum superposition, reads cannot exceed light speed, a checksum is not a signature, and a software stop is not a physical circuit break.

| Status | Meaning |
|---|---|
| `implemented` | The stated bounded behavior exists in source and tests. |
| `partial` | A model or subset exists; full target semantics remain incomplete. |
| `target-specific` | Requires a concrete ISA, OS, board or trusted backend. |
| `not-physical` | The literal claim is metaphorical/impossible; only its valid engineering analogue is retained. |
| `planned` | A concrete requirement, not an implementation claim. |

## Implemented low-level C11 contract

The new `low_level_contract` module provides:

- `pl_ll_target`: ABI version, target ID, address and word widths, byte order, bus width, cache line, CPU count, clock envelope and supported power states.
- `pl_ll_memory_map`: fixed-capacity, non-overlapping regions with read/write/execute/device/DMA/cacheability flags and access alignment.
- `pl_ll_bus`: explicit backend access with separate RAM and MMIO capabilities, width/range/permission checks, device fences and audit callbacks.
- `pl_ll_register_spec`: explicit register width, access policy, writable/reserved masks and reset value. `read-clear` reads require opt-in; writes never perform implicit read-modify-write.
- `pl_ll_bus_request_clock` and `pl_ll_bus_request_power_state`: capability-gated, target-bounded requests through trusted platform callbacks; no arbitrary voltage-write interface.
- `pl_ll_irq_registry`: fixed-capacity vector registry whose handlers declare bounded, non-blocking and no-allocation constraints.

No physical backend is shipped. A caller must supply target callbacks and capabilities. MMIO requires a device region, permissions, MMIO capability and backend; device access also requires a fence. W+X regions are rejected. This API does not map physical pages, install IRQs, switch CPU context, allocate DMA memory, load drivers or patch executable code.

## Native framework extension v1

The twenty named contracts in [Native hardware frameworks v1](NATIVE_HARDWARE_FRAMEWORKS_V1.md) extend the existing low-level boundary with target topology, typed address spaces, checked structure layouts, DMA descriptor validation, CPU register/instruction backend interfaces, typed MMIO descriptors, IRQ/exception dispatch, atomics, ABI/stack contracts, linker-section metadata, ownership leases, per-CPU reference storage, device identities, freestanding constraints, capability sets, evidence states and whole-system validation.

The new `src/native_frameworks.c` / `.h` module is a C11 bootstrap/reference bridge only. Its fake-backend tests do not prove physical register access, page mapping, DMA submission, interrupt installation, context switching, linker output or device support. A language-native Pytyliki implementation remains gated on the compiler, typed IR, verifier and conformance runner described in the [framework migration contract](NATIVE_HARDWARE_FRAMEWORKS_V1.md).

## Existing foundations reused

| Subsystem | Existing implementation |
|---|---|
| Memory | Typed views, checked slices, arenas, pools and secure release |
| Embedded lifecycle | Boot/idle/active/degraded/halted, health gates, jitter, quotas and bounded trace |
| Embedded references | MCU profiles, FLASH/SRAM budgets and masked register bank |
| Runtime transactions | Staging, generation checks, commit, rollback and migration |
| Trace provenance | Units, windows, sample counts, uncertainty and source digest |
| Native ABI | Versioned C ABI and caller-owned buffers |

Existing code is evidence only for its actual behavior. It does not prove a physical kernel, production scheduler, full MMU, crypto suite, driver stack or DSP engine.


## Kernel-owned requirement groups

The former numbered table has been moved into `.architecture/system-core.v1.json` as five module-owned groups. The source contains 100 numbered rules plus the explicitly identified **27b** register-semantics entry (101 records total); source numbering, implementation criteria and maturity labels are preserved. Ownership is split across target contract, memory, processor execution, device/security boundary and performance verification.

This specification now explains the native C11 contract and its physical/ABI boundaries. The system-core manifest is the canonical machine-readable home for the individual requirements; this document is not a second checklist or completion score.


## Safety and ABI invariants

1. Source declarations never grant MMIO, DMA, debug, clock, power, privilege or code-patch capabilities.
2. An access must fit one declared region and respect its permissions, transfer width and alignment.
3. Device I/O is routed through an explicitly supplied backend; MMIO requires backend fences.
4. Clock and power requests require explicit capabilities and target-supported envelopes. There is no raw voltage/pin-control API.
5. IRQ dispatch uses a fixed-capacity table. Handler flags are reviewable contracts, not automatic proof of WCET or ISR safety.
6. W+X regions are rejected by default; executable patching is outside this API.
7. Backend callbacks exchange width-limited values in the target's declared byte order.
8. If a post-write MMIO fence fails, the device may already have received the write. Treat completion as uncertain and use target-specific recovery.

## Verification

The native test uses a deterministic fake backend, not physical hardware. It checks target validation, memory-map boundaries, overlap and W+X rejection, read-only regions, alignment, width limits, separate RAM/MMIO capabilities, device fences, clock/power limits, audit callbacks and IRQ contracts.

A passing fake-backend test does not qualify a physical board; each target needs datasheet review, adapter-specific fault injection and hardware-in-the-loop tests.