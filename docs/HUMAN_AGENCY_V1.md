# Human Agency — Pytyliki C11 Adapter

The `agency/` directory provides a standalone bounded C11 control module for diagnostic sessions.

## Implemented

- Revisioned state snapshots, restore, compare-and-swap edits and isolated what-if preview.
- Versioned JSON export of the local revision log (state payload is byte-preserving hex).
- Capability checks and explicit confirmation for irreversible proposals.
- Adaptive access profile, deterministic shared-register merge and per-day attention budget.
- Scoped context with consumer and expiry, plus privacy receipts and subject-level erasure.

## Verify

```sh
make -C agency test
```

## Boundaries

The module is local and caller-owned; it does not change CPU settings, access registers, upload diagnostics or send reports. Hosts inject identity, timestamps and persistence. The C API uses fixed capacities and fails closed on overflow. Privacy erasure applies to records in this in-memory adapter; durable hosts must erase their own backing stores too.
