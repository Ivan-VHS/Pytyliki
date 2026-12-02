# Architecture

## Engineering entry points

| CMake target | Responsibility | Dependency direction |
|---|---|---|
| `pytyliki_division` | Checked Euclidean division and balanced partitioning | Leaf; no dependency on workstation core |
| `pytyliki_locale_tag` | Bounded locale-tag validation and canonical casing | Leaf; no dependency on workstation core |
| `pytyliki_trace` | Context-bound measurement records, cadence analysis and record comparison | Leaf; UNIX math dependency is declared on the module |
| `pytyliki_budget` | Deterministic budget calculations and bounded scenario allocation | Leaf; no dependency on workstation core |
| `pytyliki_qcs` | Bounded QCS lexer/parser and AST construction | Language-contract leaf; CLI consumes its API |
| `pytyliki_atomic_quantum` | Bounded state-vector operations | Leaf; UNIX math dependency is declared on the module |
| `pytyliki_self_product` | Deterministic bounded matrix self-composition | Leaf; no dependency on workstation core |
| `pytyliki_architecture_atlas` | Read-only architecture profile catalogue and lookup | Leaf; no hardware-probing authority |
| `pytyliki_core` | Processor discovery, bounded tests, metrics and systems contracts | Publicly aggregates the two leaf contracts for compatibility |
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

Eight leaf libraries are now independently built and directly tested. The remaining broad `pytyliki_core` still contains several responsibility families and must be decomposed using include and symbol evidence rather than by speculative file moves.
