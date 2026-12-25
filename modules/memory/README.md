# Pytyliki Memory

The module owns bounded typed views, checked slices, explicit byte-copy contracts,
caller-configurable arenas, checkpoints, fixed-block pools and secure release operations.

## Contract

- Public header: `<pytyliki/memory.h>`
- CMake target: `pytyliki_memory`
- Implementation: `src/memory.c`
- Verification: `tests/test_memory.c` and `examples/02_memory_arena.c`

The byte-copy API makes aliasing intent explicit: `pl_memory_copy_nonoverlapping`
rejects intersecting ranges before writing, while `pl_memory_move_overlapping`
uses `memmove` semantics. Both reject non-empty address ranges that would wrap
and define a zero-byte operation as a no-op, even with null pointers.

```c
pl_status_t status = pl_memory_copy_nonoverlapping(output, input, byte_count);
if (status == PL_STATUS_OVERLAPPING_RANGES) {
    /* Choose a separate destination or call the explicit move API. */
    status = pl_memory_move_overlapping(output, input, byte_count);
}
```

The fallback is appropriate only when the caller explicitly permits an
overlapping move; it is not an automatic recovery policy.

The implementation depends only on the C11 runtime and platform allocation
primitives. It does not include or call processor discovery, CLI, hardware
policy, telemetry or transaction code.

## Compatibility

`pytyliki_core` publicly links the module so existing aggregate consumers keep
resolving the memory API. The former `src/memory.h` path remains as a thin
compatibility include. New consumers should use the namespaced public header
and link `pytyliki_memory` directly when no other core facilities are needed.

The focused memory regression test and arena example link directly to the
standalone target, without the aggregate core.

## Build

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki_memory pytyliki-memory-tests pytyliki-example-memory-arena
ctest --test-dir build -R 'memory-view-arena-pool-tests|example-memory-arena' --output-on-failure
```
