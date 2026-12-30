# Pytyliki Core v1.1 — implemented memory-contract increment

**Primary language:** Pytyliki  
**Bootstrap:** bounded C11 source frontend and native memory module  
**Status:** native memory APIs implemented in the branch; source frontend checks their signatures/effects; source lowering and execution remain missing.

## Accepted source operations

| Intrinsic | Type signature | Effects |
|---|---|---|
| `memory.copy_nonoverlapping` | `(mut_bytes, bytes, usize) -> result_void` | `memory_read, memory_write` |
| `memory.move_overlapping` | `(mut_bytes, bytes, usize) -> result_void` | `memory_read, memory_write` |
| `memory.zeroize` | `(mut_bytes, usize) -> result_void` | `memory_write` |

The two copy operations deliberately have separate intrinsic IDs. Non-overlapping copy validates both numeric address ranges, rejects intersection before writing, and leaves the destination unchanged on rejection. Overlapping move validates its inputs and uses `memmove` semantics. An empty operation is a no-op.

`memory.zeroize` is implemented in the native memory module using volatile byte stores. It returns a typed status on invalid non-empty input or address overflow; an empty range is a no-op. This protects the wipe from dead-store elimination in the native implementation.

## Verified source form

See [memory_contracts.ptl](../examples/function-first/memory_contracts.ptl). It exercises the typed declarations and effect checks. The current frontend parses and checks these operations only; it does not generate machine code or execute them.

## Build integration

The root CMake graph now builds and installs `pytyliki_source_frontend`, `pytyliki-source-check`, and `pytyliki_source.h`. CTest includes the frontend unit suite and both canonical source examples. This corrects the prior state in which the frontend source/test files existed but were not wired into the root CMake graph.

## 200-point checklist boundary

This increment closes the native memory copy contract in point 2 and a native secure-wipe primitive in point 13. It does not claim that all 200 requirements are implemented. See [the 200-point realization ledger](PYTYLIKI_LOW_LEVEL_200_POINT_REALIZATION_V1.md) for the full current evidence boundary and next compiler/runtime gates.
