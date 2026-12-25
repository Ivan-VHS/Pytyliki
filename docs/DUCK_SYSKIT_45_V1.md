# Duck System Toolkit — 45 Pytyliki Core v1 entrypoints

**Source:** Pytyliki Core v1 (.ptl)  
**Target declaration:** x86_64  
**Modules:** 3 × 15 functions  
**Runtime status:** source parsing/type/effect checking only

## What was added

Pytyliki Core v1 now has an opaque `system_capability` type and typed system-provider intrinsics for process inspection, filesystem read/watch, network inspection, memory inspection, device inspection, kernel inspection, scheduler inspection, binary inspection, security inspection, clock reads, mount inspection, planning, simulation, local measurement and bounded event waits.

Each utility is a typed entrypoint with this shape:

```text
fn utility(cap: system_capability, request: bytes, output: mut_bytes)
    -> result_usize effects(domain_effect, memory_read, memory_write) {
    return system.domain_intrinsic(cap, "utility-id", request, output);
}
```

The capability is opaque: a source declaration does not construct or grant it. A future Duck provider must validate the exact requested operation and authority for every call. Unknown operations must be denied.

## The 45 entrypoints

The source files live in `examples/function-first/duck_syskit/`:

- `system_observability.ptl` — 15 entrypoints.
- `system_storage_runtime.ptl` — 15 entrypoints.
- `system_events_security.ptl` — 15 entrypoints.

The complete source-to-function-to-effect mapping is in `catalog.v1.json`.

## Verification

From the Pytyliki repository root:

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki-source-check pytyliki-source-tests
ctest --test-dir build -R 'duck-syskit|source-function' --output-on-failure
```

The three Duck source checks each require `verified functions=15`. Unit tests cover the opaque capability type, stable intrinsic id, effect enforcement, type mismatch and rejection of unknown provider operations.

## Honest implementation boundary

This deliverable is **45 Pytyliki source entrypoints**, not 45 executable programs yet. Pytyliki Core v1 currently parses, type-checks and effect-checks the straight-line source subset; it does not emit machine code or run a provider. DABI64 lowering, ELF emission, Duck user-mode IPC/provider implementation, QEMU tests and OS installation remain unimplemented. The DAK-side catalogue records this explicitly and does not register the tools as launchable system applications.
