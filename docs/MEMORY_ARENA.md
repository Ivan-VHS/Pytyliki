# Bounded memory kernel

| Primitive | Contract |
|---|---|
| Typed view | pointer + element count |
| Non-overlapping copy | checked byte ranges; reject alias before writing |
| Overlapping move | explicit `memmove` semantics |
| Slice | checked offset/length |
| Arena | fixed capacity |
| Checkpoint | rewind to valid offset |
| Pool | fixed-size blocks |
| Telemetry | used, capacity, high-water mark |

Check integer overflow before allocation/access. Invalid ranges fail explicitly; no implicit unbounded growth.

Use `pl_memory_copy_nonoverlapping` when source and destination must be disjoint;
it returns `PL_STATUS_OVERLAPPING_RANGES` without modifying the destination if
the byte ranges intersect. Use `pl_memory_move_overlapping` when overlap is
permitted and must be handled safely. Both APIs validate pointer-range arithmetic
before calling the C library primitive. A zero-byte request is a successful no-op.
