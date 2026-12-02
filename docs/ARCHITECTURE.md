# Architecture

## Native build boundaries

| CMake target | Responsibility | Dependency direction |
|---|---|---|
| `pytyliki_division` | Checked Euclidean division and balanced partitioning | Leaf; no dependency on workstation core |
| `pytyliki_locale_tag` | Bounded locale-tag validation and canonical casing | Leaf; no dependency on workstation core |
| `pytyliki_core` | Processor discovery, bounded tests, metrics and systems contracts | Publicly aggregates the two leaf contracts for compatibility |
| `pytyliki_audio_dsp` | Standalone offline audio-analysis and genre kernels | Independent of core and FFI |
| `pytyliki_ffi` | Versioned native ABI and diagnostics adapter | Depends on core |
| CLI / Win32 GUI | Arguments, interaction and reports | Clients of public core interfaces |

## Functional layers

| Layer | Responsibility |
|---|---|
| Safety layer | Read-only defaults, checked arithmetic and capability boundaries |
| TRACE | Context-bound measurement records |
| PFL dependency core | Bounded typed measurement graph, provenance and pure derivation |
| Workframe planner | Bounded C11 node plans, caller-owned buffers and deterministic replica reconciliation |
| Tests | Unit, regression, ABI, offline-analysis and platform checks |

Flow: input → validation → bounded module → structured result → optional export. PFL consumes validated TRACE records and caller-supplied constants; its pure dependency evaluation does not poll hardware. Processor discovery and source inspection remain read-only. GUI is Windows-only; portable core availability depends on platform APIs.

The leaf-target extraction is the first build-graph split. The remaining broad `pytyliki_core` still contains several responsibility families and must be decomposed using include and symbol evidence rather than by speculative file moves.
sibility |
|---|---|
| CLI / Win32 GUI | arguments, interaction, reports |
| C11 core | CPU probes, bounded tests, parser and metrics |
| Safety layer | read-only defaults, checked arithmetic and safety boundaries |
| TRACE | context-bound measurement records |
| PFL dependency core | bounded typed measurement graph, provenance and pure derivation |
| Workframe planner | src/workframe.c and src/workframe.h | bounded C11 node plans, caller-owned buffers and deterministic replica reconciliation |
| Tests | unit, regression and platform checks |

Flow: input → validation → bounded module → structured result → optional export. PFL consumes validated TRACE records and caller-supplied constants; its pure dependency evaluation does not poll hardware. Processor discovery and source inspection remain read-only. GUI is Windows-only; portable core availability depends on platform APIs.
