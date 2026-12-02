# Pytyliki Memory

The memory module owns bounded typed views, checked slices, caller-configurable
arenas, checkpoints, fixed-block pools and secure release operations.

## Boundary

- Public header: `<pytyliki/memory.h>`
- Build target: `pytyliki_memory`
- Implementation: `src/memory.c`
- Verification: repository test `tests/test_memory.c` and example
  `examples/02_memory_arena.c`

The module depends only on the C11 runtime and platform allocation primitives.
It does not include or call the Pytyliki processor, CLI, hardware, policy,
telemetry or runtime-transaction layers.

## Compatibility

The root `pytyliki_core` target links `pytyliki_memory` publicly so existing
consumers that link the aggregate target continue to resolve the memory API.
New consumers should link `pytyliki_memory` directly when they only need this
contract. The memory test and arena example use the direct target to keep the
module independently verifiable.

## Build

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki_memory pytyliki-memory-tests pytyliki-example-memory-arena
ctest --test-dir build -R 'memory-view-arena-pool-tests|example-memory-arena' --output-on-failure
```
