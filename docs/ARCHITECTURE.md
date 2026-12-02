# Architecture

| Layer | Responsibility |
|---|---|
| CLI / Win32 GUI | arguments, interaction, reports |
| C11 core | CPU probes, bounded tests, parser, processor-language registry and metrics |
| Safety layer | read-only defaults, checked arithmetic and safety boundaries |
| PTFR | bounded fault-event cadence analysis and recovery decisions | caller-owned state; no kernel or hardware writes |
| RAS adapters | WHEA/ETW and EDAC ingestion plus evidence checkpointing | operating-system published data only |
| Placement adapter | current application-thread placement with restore snapshot | explicit opt-in; no processor hotplug |
| TRACE | context-bound measurement records |
| Language workbench | profile registry, bounded source scanner, target masks and inert toolchain plans |
| Tests | unit, regression and platform checks |

Flow: provider → normalized event → evidence ledger → PTFR correlation/policy → structured report. Unknown source location is preserved as unknown, never inferred as a CPU or worker. Hardware discovery and event collection are read-only; affinity is an explicit opt-in operation scoped to the calling application thread.
