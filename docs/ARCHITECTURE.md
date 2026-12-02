# Architecture

## Engineering entry points

| CMake target | Responsibility | Dependency direction |
|---|---|---|
| `pytyliki_division` | Checked Euclidean division and balanced partitioning | Leaf; no dependency on workstation core |
| `pytyliki_locale_tag` | Bounded locale-tag validation and canonical casing | Leaf; no dependency on workstation core |
| `pytyliki_memory` | Typed views, checked slices, arenas, checkpoints, pools and secure release | Independent C11 leaf; no dependency on workstation core |
| `pytyliki_core` | Processor discovery, bounded tests, metrics and systems contracts | Publicly aggregates division, locale-tag and memory leaves for compatibility |
| `pytyliki_audio_dsp` | Standalone offline audio-analysis and genre kernels | Independent of core and FFI |
| `pytyliki_ffi` | Versioned native ABI and diagnostics adapter | Depends on core |
| CLI / Win32 GUI | Arguments, interaction and reports | Clients of public core interfaces |

## Functional layers

| Layer | Responsibility |
|---|---|
| Safety layer | Read-only defaults, checked arithmetic and capability boundaries |
| TRACE | Context-bound measurement records, cadence analysis and deterministic comparison |
| PFL dependency core | Bounded typed measurement graph, provenance and pure derivation |
| Workframe planner | Bounded C11 node plans, caller-owned buffers and deterministic replica reconciliation |
| Tests | Unit, regression, ABI, offline-analysis and platform checks |

Flow: input → validation → bounded module → structured result → optional export. PFL consumes validated TRACE records and caller-supplied constants; its pure dependency evaluation does not poll hardware. Processor discovery and source inspection remain read-only. GUI is Windows-only; portable core availability depends on platform APIs.

The core compiles through six responsibility OBJECT targets: foundations, processor, compute, measurement, flow/runtime and evolution. Bounded memory is now a separately linkable C11 static leaf, removed from the compute OBJECT group; `pytyliki_core` publicly aggregates the leaf for compatibility. Division, locale-tag and offline audio DSP remain separately linkable leaves. The remaining OBJECT targets establish compilation ownership; converting them into independent static archives still requires symbol/include graph evidence and module-local tests. See [Source Decomposition v1](SOURCE_DECOMPOSITION_V1.md).
