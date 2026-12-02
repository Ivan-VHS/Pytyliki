# Architecture

## Engineering entry points

- [Engineering governance v1](ENGINEERING_GOVERNANCE_V1.md) — SSOT, verification and release rules.
- [Architecture Decision Records](adr/README.md) — accepted module ownership and ABI decisions.
- [Mathematical traceability](../math/README.md) — selected numeric and dependency invariants.
- [Architectural restructuring program](ARCHITECTURAL_RESTRUCTURING_PROGRAM_V1.md) — target module boundaries and migration gates.

| Layer | Responsibility |
|---|---|
| CLI / Win32 GUI | arguments, interaction, reports |
| C11 core | CPU probes, bounded tests, parser and metrics; compatibility aggregate target |
| Safety layer | read-only defaults, checked arithmetic and safety boundaries |
| PTFR | bounded fault-event cadence analysis and recovery decisions | caller-owned state; no kernel or hardware writes |
| RAS adapters | WHEA/ETW and EDAC ingestion plus evidence checkpointing | operating-system published data only |
| Placement adapter | current application-thread placement with restore snapshot | explicit opt-in; no processor hotplug |
| TRACE | context-bound measurement records |
| Language workbench | profile registry, bounded source scanner, target masks and inert toolchain plans |
| Tests | unit, regression and platform checks |

Flow: input → validation → bounded module → structured result → optional export. PFL consumes validated TRACE records and caller-supplied constants; its pure dependency evaluation does not poll hardware. Processor discovery and source inspection remain read-only. GUI is Windows-only; portable core availability depends on platform APIs.


## Independently built memory module

The bounded memory API is owned by `modules/memory/` and built as the standalone
C11 target `pytyliki_memory`. It exposes typed views, checked slices, arenas,
checkpoints and fixed-block pools through `<pytyliki/memory.h>`. The module has
no dependency on processor discovery, CLI, hardware policy or transaction code.
The `pytyliki_core` target keeps a public link to it as a compatibility umbrella;
the dedicated memory test and arena example link directly to `pytyliki_memory`
to verify the boundary independently.
