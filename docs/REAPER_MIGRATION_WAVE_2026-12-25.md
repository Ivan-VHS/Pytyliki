# Pytyliki Reaper migration wave 1

**Target:** Reaper `.rpr`  
**Wave status:** partial source-parity slice added; native allocator retirement remains blocked.

## Migrated source behavior

`automation/reaper/memory_arena.rpr` expresses the deterministic metadata rules demonstrated by `examples/02_memory_arena.c`: capacity admission, power-of-two alignment, padding, used/peak accounting, checkpoints, rewind and stale-mark rejection.

The state is an immutable Reaper value. This is a policy/algorithm port, not a native allocator: it does not reserve host memory, clear bytes, return pointers or replace the C ABI. Those operations remain behind the native boundary until Reaper has a verified target allocator and ABI.

The regression suite is executed by the existing Reaper language workflow on both tree-walk and VM engines.
