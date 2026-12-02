# Architecture

| Layer | Responsibility |
|---|---|
| CLI / Win32 GUI | arguments, interaction, reports |
| C11 core | CPU probes, bounded tests, parser and metrics; compatibility aggregate target |
| Safety layer | read-only defaults, checked arithmetic and safety boundaries |
| TRACE | context-bound measurement records |
| PFL dependency core | bounded typed measurement graph, provenance and pure derivation |
| Workframe planner | src/workframe.c and src/workframe.h | bounded C11 node plans, caller-owned buffers and deterministic replica reconciliation |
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
