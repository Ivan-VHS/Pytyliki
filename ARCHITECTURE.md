# Pytyliki — Native Processor Evidence Architecture

**Product boundary:** one portable C11 processor-characterization and performance-evidence workbench. Pytyliki does not own audio production, DSP, sample generation, OS privilege policy or driver mutation.

## Canonical evidence path

```text
Host snapshot → capability profile → bounded measurement plan
             → CPU/system workload → evidence receipt
             → compatibility check → comparison
```

The CLI, Windows Workbench and native FFI are adapters over the same C11 core. Discovery, measurement policy, provenance and result semantics belong to the core; presentation and transport adapters do not implement parallel measurement rules.

## Build and source ownership

| Owner | CMake source group / target | Responsibility |
|---|---|---|
| **Foundation** | `pytyliki_foundation_objects` | C11 foundations, buffers, low-level contracts and error implementation. |
| **Processor** | `pytyliki_processor_objects` | Processor discovery, topology, capability profiles and CPU suite. |
| **Compute** | `pytyliki_compute_objects` | Numeric operations, metric geometry/registry and bounded compute kernels. |
| **Measurement** | `pytyliki_measurement_objects` | Clock, repetitions, benchmark statistics and measurement control. |
| **Flow / runtime** | `pytyliki_flow_runtime_objects` | Typed PFL graph, pipeline, policy, transactions, snapshots and workframes. |
| **Evolution** | `pytyliki_evolution_objects` | Improvement/evolution algorithms, APSIA, syntax, Berry, MTTE, Ironclad and Forge/Trimatrix systems. |
| **Native contracts** | `pytyliki_native_contract_objects` | ABI layout, evidence, file integrity, hardware-resource contracts, processor control/evidence, topology and platform-specific diagnostic adapters. |
| **Compatibility aggregate** | `pytyliki_core` | Public aggregate preserving the existing native link contract. |
| **Native boundary** | `pytyliki_ffi` | Versioned C ABI and stable diagnostics adapter over the core. |
| **Independent leaves** | `pytyliki_memory`, `pytyliki_division`, `pytyliki_locale_tag`, `pytyliki_qcs`, `pytyliki_atomic_quantum`, `pytyliki_trace`, `pytyliki_budget`, `pytyliki_self_product`, `pytyliki_architecture_atlas`, `pytyliki_softgpu`, `pytyliki_offline_tensor` | Narrow, independently testable native mechanisms with explicit dependencies. |

Each implementation source belongs to exactly one core OBJECT group. The root CMake configuration checks this invariant and fails before generation if a source is registered in more than one group. This prevents the same translation unit from being compiled twice into the aggregate and gives every implementation file one build owner.

## Runtime and trust boundaries

- Processor discovery and evidence collection are observational by default.
- Bounded measurement requests carry explicit input, memory and execution limits.
- The reversible affinity lease applies only to the calling benchmark thread and requires an explicit opt-in request.
- DAK owns kernel privilege and system policy; OPlague owns device/driver evidence and approved lifecycle policy.
- Reaper owns language/compiler semantics. Pytyliki may expose native mechanisms through a versioned ABI but does not become a second language runtime.
- **VentuSample is the sole audio-production and DSP owner.** Pytyliki contains no audio render-profile, audio workload-budget, audio-analysis, synthesis or general DSP modules.
- UI and CLI surfaces submit the same typed requests and render the same structured result/error model.

## Verification

The canonical native checks are configured through the repository root CMake project and CTest. Focused leaf targets link to their owning library; the full workstation build verifies the compatibility aggregate and FFI. Sanitizer builds remain an additional validation mode.

A CMake configure pass verifies unique source ownership; a successful compile and test run for the exact PR head is still required before any module is promoted as verified. The OBJECT decomposition does not by itself prove all modules are independent static libraries or that optional Python support tooling has been retired.
