# Architecture

## Engineering entry points

- [Engineering governance v1](ENGINEERING_GOVERNANCE_V1.md) — SSOT, verification and release rules.
- [Architecture Decision Records](adr/README.md) — accepted module ownership and ABI decisions.
- [Mathematical traceability](../math/README.md) — selected numeric and dependency invariants.
- [Architectural restructuring program](ARCHITECTURAL_RESTRUCTURING_PROGRAM_V1.md) — target module boundaries and migration gates.

| Layer | Responsibility |
|---|---|
| CLI / Win32 GUI | arguments, interaction, reports |
| C11 core | CPU probes, bounded tests, parser and metrics |
| Safety layer | read-only defaults, checked arithmetic and safety boundaries |
| TRACE | context-bound measurement records |
| PFL dependency core | bounded typed measurement graph, provenance and pure derivation |
| Workframe planner | src/workframe.c and src/workframe.h | bounded C11 node plans, caller-owned buffers and deterministic replica reconciliation |
| Tests | unit, regression and platform checks |

Flow: input → validation → bounded module → structured result → optional export. PFL consumes validated TRACE records and caller-supplied constants; its pure dependency evaluation does not poll hardware. Processor discovery and source inspection remain read-only. GUI is Windows-only; portable core availability depends on platform APIs.
