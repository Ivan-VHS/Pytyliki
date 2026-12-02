# Pytyliki DAK Native Systems Profile v1

**Profile:** `pytyliki.target.dak-native/v1`  
**Status:** target architecture; no new privileged operation is claimed as shipped  
**Current implementation substrate:** native C11 core and workstation APIs  
**Primary target:** x86-64 Intel/AMD; Elbrus requires a separate qualified backend

## 1. Role

Pytyliki is DAK's native mechanism and hardware-facing implementation layer. It owns target-specific state transitions and the code that must execute close to the processor, memory controller, interrupt controller or device.

Pytyliki does not own the meaning of `.rpr` source. Reaper owns typed requests, system policy and orchestration. Pytyliki consumes versioned, validated inputs and implements or rejects the requested mechanism. It must not add a second Reaper parser.

The current Pytyliki repository is a C11 processor-systems workstation with a native C ABI. The contracts below specify the DAK target; they do not claim that a Pytyliki programming-language compiler, physical driver stack or privileged DAK runtime already exists.

## 2. Trust and execution boundary

Three execution domains must remain separate:

| Domain | Allowed behavior | Forbidden inference |
|---|---|---|
| Host workstation | Read-only CPU/memory discovery, bounded measurements, static inspection and fake hardware tests | Host privileges do not imply DAK kernel privileges |
| DAK native kernel/backend | Explicit privileged operations after boot, capability and target checks | A Reaper policy result is not authorization by itself |
| Device/fake backend | Deterministic simulation and fault injection | A fake register or DMA model is not physical hardware evidence |

The native boundary validates every request again. Invalid lengths, address ranges, handle generations, alignment, ownership, capability, device identity or state transitions fail closed.

## 3. Native subsystem ownership

| Subsystem | Pytyliki mechanism | Reaper contract that drives it |
|---|---|---|
| Boot | CPU bootstrap, firmware handoff decoding, early allocation and architecture entry | Boot phase, target and trust policy |
| Memory | Frame allocator, page-table construction, address-space mapping, protection and TLB invalidation | Mapping permissions, quotas, address-space and fault policy |
| Interrupts | GDT/TSS/IDT, vector routing, controller, timer and deferred work | Interrupt class, lifecycle, priority and admission policy |
| Scheduler | Context switch, run queue, wake/sleep, preemption and per-CPU state | Priority, deadline, fairness, CPU affinity and budget |
| Processes/syscalls | Process context, syscall entry/return, handles and teardown | Process lifecycle, sandbox and capability policy |
| IPC/services | Bounded queues, shared-memory transport, wait/wake and service handles | Message policy, dependency graph, service lifecycle |
| Devices | PCI/ACPI discovery, resource ownership, MMIO mapping, IRQ and DMA/IOMMU lifecycle | Driver manifest, device class and resource admission |
| Storage/network | Block and packet primitives, ring queues, bounded parsers and hooks | Mount, route, endpoint and access policy |
| Graphics/input | Framebuffer/GPU mechanism, input events, presentation and synchronization | Display/session policy and accessibility configuration |
| Audio backend | Device clock, ring buffers, DMA, IRQ, period scheduling and stream ownership | Audio profile, rate, channel and latency admission |
| Build target | Native target lowering support, object metadata, relocation and DABI64 adapters | Reaper target, optimization and release policy |

Each row is a desired ownership boundary, not an implementation status assertion. The feature ledger remains authoritative.

## 4. Fundamental native types

Native interfaces must use explicit types rather than overloaded integers:

- physical and virtual addresses are distinct opaque values;
- user and kernel virtual ranges are distinct domains;
- frame identifiers, page counts, page order and byte lengths are distinct quantities;
- CPU identifiers, APIC identifiers and logical indices are distinct;
- interrupt vectors, IRQ routes, device identifiers and capability handles are distinct;
- DMA direction, cache policy, memory attributes and device ownership are explicit enums;
- timestamps, clock ticks, durations and deadlines carry source/frequency context;
- all externally visible structures have fixed-width fields, defined padding and version identifiers.

The C implementation uses `stdint.h`, checked range helpers and explicit alignment. Public ABI structures must not contain compiler-dependent bitfields, unqualified `long`, native pointers or C++ objects.

## 5. Memory subsystem contract

The target memory mechanism is decomposed into independently verifiable modules:

1. firmware memory-map ingestion and normalization;
2. reserved-range classification;
3. physical-frame allocator;
4. page-table construction and permission translation;
5. virtual-address range manager;
6. mapping/unmapping transaction;
7. TLB invalidation and shootdown;
8. kernel/user memory-copy boundary;
9. DMA/IOMMU mapping;
10. memory accounting and diagnostics.

Required invariants:

- every range is half-open: `[start, start + length)`;
- range-end calculation is checked for overflow before any mutation;
- usable frames never overlap firmware, kernel, bootloader, MMIO or reserved ranges;
- a frame has exactly one owner or one explicitly shared state;
- page-table entries satisfy target alignment and legal flag combinations;
- writable+executable user mappings are denied unless a narrowly specified policy grants them;
- unmapping invalidates translations before frames are reused;
- TLB shootdown acknowledgements are accounted for before reclamation;
- DMA buffers have a declared direction, alignment, cache policy and device owner;
- failed multi-step mapping operations roll back or return a clearly described partial state.

A host-side allocator test cannot establish page-table correctness. Hardware-backed tests require the DAK target and fault-injection evidence.

## 6. Interrupt and timer contract

Interrupt handling is split into a bounded top half and deferred work:

- entry uses the declared privilege stack and per-vector IST policy;
- register and machine-state preservation follows the target ABI;
- the top half acknowledges or masks the source according to the owning controller;
- no heap allocation, blocking, filesystem/network call, formatting or unbounded loop occurs in hard IRQ context;
- work requiring extended processing moves to a bounded queue;
- queue overflow has an explicit drop/coalesce/fault policy;
- timer readings carry source identity, width and frequency;
- wraparound arithmetic is checked against a declared maximum interval;
- vector registration, masking, unregistration and teardown are serialized against in-flight handlers.

An interrupt registration is a resource with a lifecycle, not a Boolean flag. Teardown must prove that no handler or deferred item can still reference released state.

## 7. Scheduler and process contract

The scheduler mechanism must expose a minimal deterministic core:

- task states and valid transitions;
- per-CPU ready queues and explicit remote wakeup;
- priority and deadline ordering with a declared tie-breaker;
- bounded starvation/fairness policy;
- timer-driven preemption and cooperative yield;
- context-switch save/restore contract;
- stack guard and canary policy;
- task budget accounting with source clock;
- idle and halt behavior;
- cancellation, exit and reaping semantics.

No scheduler policy may be inferred from UI state or benchmark score. Reaper supplies a typed policy request; Pytyliki checks current CPU, task, capability and resource state before it applies the mechanism.

Processes and threads require generation-checked handles. A stale handle must never alias a newly allocated object. Syscall parameters are copied or pinned into validated bounded buffers before use.

## 8. Syscall, IPC and DABI64 boundary

Every native entry has a stable identifier and versioned layout. A syscall contract defines:

- calling convention and preserved registers;
- argument widths and signedness;
- user-buffer direction, capacity and lifetime;
- capability and owner checks;
- maximum work and allocation;
- status/error codes;
- cancellation and interruption behavior;
- output initialization on failure.

IPC queues declare maximum message size, capacity, producer/consumer ownership and backpressure behavior. Shared-memory transport requires an explicit mapping grant, access mode and teardown handshake.

The DABI64 implementation must have compile-time layout assertions and host tests for all public structures. Kernel-side validation remains mandatory even when Reaper's type checker accepts the caller.

## 9. Device and DMA contract

A device driver cannot obtain authority from a device class string. It must receive a validated device handle and a bounded set of resources.

The target driver lifecycle is:

```text
discovered
 -> identified
 -> resources validated
 -> capability granted
 -> mapped / initialized
 -> operational
 -> quiescing
 -> unmapped / released
```

Any failure transitions to a defined safe state and releases resources in reverse acquisition order.

MMIO requirements:
- map only the exact validated register range;
- check offset, width and alignment for every access;
- model read-only, write-only, read/write and write-one-to-clear semantics;
- define required barriers and ordering;
- never treat `volatile` alone as an atomic or device-ordering guarantee.

DMA requirements:
- validate buffer capacity, alignment and direction;
- map through the correct IOMMU/domain when available;
- perform required cache clean/invalidate transitions;
- transfer ownership to the device only at submission;
- return ownership only after completion or a proven cancellation;
- block reclamation while a device may still access memory.

These are target contracts. The current embedded register bank and fake backend do not implement physical MMIO or DMA.

## 10. CPU feature and performance contract

CPU discovery and ISA execution are separate operations. Pytyliki may report detected features, but a target backend must establish that the OS has enabled and preserved the corresponding state before dispatching optional instructions.

The feature record includes:
- vendor/family/model/stepping and microcode evidence when available;
- logical processor and core topology;
- core class for hybrid processors where verified;
- CPUID feature bits;
- OS-managed extended state and usable XSTATE components;
- per-feature implementation and fallback status.

Every optimized kernel has a scalar reference, declared preconditions, alignment contract, input bounds and differential tests. Measurement code records CPU affinity, warm-up, repetition, timer source, background conditions and integrity checks. Benchmark results never authorize a privileged scheduler or frequency change.

## 11. Graphics and audio backends

Graphics and audio mechanisms are user-facing drivers/services, not kernel policy languages.

Graphics work owns:
- device/resource discovery and typed GPU handles;
- bounded command and memory submission;
- synchronization/fence lifetime;
- display mode and presentation state;
- input transport and hotplug events;
- device loss and reset handling.

Audio work owns:
- clock and period discovery;
- preallocated DMA/ring-buffer lifecycle;
- stream ownership and channel/rate negotiation;
- period wakeups and deadline reporting;
- underrun/overrun handling;
- safe device stop and buffer reclamation.

DSP transformation itself belongs to Ventu's bounded processing library. The driver must never load or execute an arbitrary Reaper source file in interrupt context.

## 12. Error, rollback and observability

Native APIs return stable status values. Every failure path defines whether state is unchanged, rolled back or partially committed. Partially committed results must identify every resource still owned by the caller.

Diagnostics are bounded and non-blocking in kernel/interrupt contexts. Events carry subsystem, operation, status, source clock and correlation ID. Formatting, persistence and export occur outside the critical path.

No diagnostic or benchmark API may mutate affinity, frequency, voltage, scheduling or device configuration unless a separately privileged and explicitly consented DAK service exists.

## 13. Testing requirements

| Layer | Required tests |
|---|---|
| Arithmetic and memory ranges | Boundary, overflow, overlap, invalid alignment and property tests |
| Allocator | Exhaustion, fragmentation, double-free, reserved-range exclusion and rollback |
| Paging | Permission matrix, canonical address checks, mapping replacement and TLB lifetime |
| Interrupts | Vector/IST routing, nesting, teardown race and queue overflow |
| Scheduler | Deterministic ordering, fairness, wrap-safe deadlines, starvation and cancellation |
| Syscalls/IPC | Layout assertions, malformed buffers, stale handles, capability denial and backpressure |
| Drivers | Fake register semantics, resource exhaustion, device loss and failure injection |
| DMA | Alignment, direction, cache transition, timeout, cancellation and use-after-unmap |
| CPU dispatch | Scalar-vs-vector differential tests and OS-state gating |
| QEMU/target | BIOS + UEFI boot, exception path, memory faults and reproducible logs |

A test is evidence only for the boundary it actually executes. Fake-device success does not qualify physical hardware.

## 14. Migration and acceptance

The current C11 code remains the native bootstrap layer for Pytyliki. DAK system work must move into independently owned native modules with module-local tests and a versioned DABI64 contract. The Reaper-to-Pytyliki bridge must consume verified typed requests; Pytyliki must not parse `.rpr`.

No new privileged API becomes `implemented` until source, test, build and QEMU/target evidence exist. Elbrus support remains a separate backend and qualification effort.

This profile deepens Pytyliki's role without turning a read-only workstation or a simulated hardware model into an imaginary operating-system kernel.
