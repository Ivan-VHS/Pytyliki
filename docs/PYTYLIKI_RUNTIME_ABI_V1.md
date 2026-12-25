# Pytyliki Runtime ABI v1 — bounded scalar reference

**Status:** implemented host reference ABI slice; no production allocator, scheduler, native runtime loader or host-effect adapter.

## Scope

This ABI defines the first interoperable scalar/value/error and execution-budget boundary used by Pytyliki Core:

- `unit`, `i64` and `bool` scalar values in the same 16-byte payload/kind/flags layout as the corresponding published DABI64 tags;
- a separate structured runtime error record, rather than inventing DABI64 value tags;
- borrowed byte views with explicit pointer/length validation and no ownership transfer;
- a fixed-layout runtime context with a fuel budget, memory accounting ceiling and call-depth limit;
- checked signed i64 arithmetic reference semantics.

The runtime module is allocation-free, performs no I/O and grants no host capability. Memory accounting reserves/release counters only; it is not an allocator. The borrowed-view validator checks metadata/range arithmetic only; it cannot prove that an address maps readable memory. The kernel/process adapter must validate user memory.

## Layout

| Type | Layout |
|---|---|
| `pytyliki_runtime_value_v1` | 16 bytes: payload u64, kind u32, flags u32 |
| `pytyliki_runtime_error_v1` | 16 bytes: code u32, reserved u32, detail u64 |
| `pytyliki_runtime_result_v1` | 32 bytes: value + error |
| `pytyliki_runtime_bytes_v1` | 24 bytes: data pointer, byte length, flags, reserved |
| `pytyliki_runtime_context_v1` | 56 bytes: version/flags + fuel + memory + call-depth counters |

Scalar kind tags 0, 1 and 2 match DABI64 v1 UNIT, I64 and BOOL. Unsupported DABI64 kinds (string/array/iterator) are not accepted as scalar runtime values and are not implicitly reinterpreted.

## Semantics

- Every reference arithmetic operation consumes one unit of fuel before computing.
- Fuel exhaustion returns a structured error without wrapping the budget.
- Addition, subtraction, multiplication and division are signed i64 operations with explicit overflow and divide-by-zero errors.
- Memory reserve checks `bytes <= limit - live`; release cannot reduce live bytes below zero.
- Call entry is bounded by `max_call_depth`; leaving an empty call stack is an invalid state.
- Borrowed byte views must have zero flags/reserved fields, a non-null pointer for non-empty views, a length within the caller's bound and a non-wrapping address range.
- Runtime scalar flags must be zero; unit payload must be zero; boolean payload must be 0 or 1.

## API and tests

Public API: `src/pytyliki_runtime.h`  
Implementation: `src/pytyliki_runtime.c`  
Regression suite: `tests/test_pytyliki_runtime.c`  
CTest: `pytyliki-runtime-abi-v1`

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki-runtime-tests
ctest --test-dir build --output-on-failure -R pytyliki-runtime-abi-v1
```

## Explicit non-goals

This version does not provide object ownership, reference counting, borrow checking, arenas/allocators, garbage collection, string encoding operations, arrays/iterators, async tasks, thread scheduling, panic unwinding, exception propagation, foreign-function calls or syscalls. It does not activate any DAK capability. Those require later ABI revisions plus independent negative/boundary tests and target integration evidence.
