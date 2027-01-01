# One Program Contract — Pytyliki

**Target product:** Pytyliki Workbench  
**Canonical owner:** the C11 measurement and host-evidence core  
**Primary build:** the root CMake project  
**Application boundary:** one host-inspection and reproducible-measurement product.

## Composition

One application facade owns the complete user workflow:

1. **Atlas** — host facts, CPU/device capabilities and provenance.
2. **Probe** — bounded, source-attributed observations.
3. **Gauge** — benchmark primitives, units and measurement validity.
4. **Runbook** — workload selection, warm-up, repetitions and stop policy.
5. **Receipt** — immutable inputs, environment, raw results and validity.
6. **Compare** — compatible-run comparison and derived statistics.
7. **Workbench / CLI** — two presentation modes over the same services.

## Single-program rules

- The C11 core is the only owner of probing, measurement and receipt semantics.
- CLI, desktop Workbench, scripts and automation call the same application facade.
- Platform adapters provide capabilities; they do not create competing measurement engines.
- Audio/DSP, compiler semantics and operating-system kernel ownership remain outside this product.
- Build, tests, fixtures, documentation and assets support the one application; they are not separate products.

## Migration gate

Map every current executable and command to one of the modules above. Remove duplicate implementations only after callers use the canonical facade and regression tests prove output parity. Preserve raw evidence and existing report compatibility.

**Completion means:** one installable Pytyliki product, one authoritative C11 core, one command model, and multiple thin presentation adapters—not a single oversized source file.
