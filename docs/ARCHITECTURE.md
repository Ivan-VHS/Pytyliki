# Architecture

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
