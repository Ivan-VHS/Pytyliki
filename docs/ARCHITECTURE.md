# Architecture

| Layer | Responsibility |
|---|---|
| CLI / Win32 GUI | arguments, interaction, reports |
| C11 core | CPU probes, bounded tests, parser and metrics |
| GORN C11 framework | heterogeneous mathematical dialect profiles, explicit parser adapters and canonical IR | bounded, local and separate from QCS; domain engines are phased work |
| Safety layer | read-only defaults, checked arithmetic and safety boundaries |
| TRACE | context-bound measurement records |
| Tests | unit, regression and platform checks |

Flow: input → validation → bounded module → structured result → optional export. processor discovery and source inspection are read-only. GUI is Windows-only; portable core availability depends on platform APIs.
