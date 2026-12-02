# Architecture

| Layer | Responsibility |
|---|---|
| CLI / Win32 GUI | arguments, interaction, reports |
| C11 core | CPU probes, bounded tests, parser and metrics |
| GORN C11 framework | heterogeneous mathematical dialect profiles, explicit parser adapters and canonical IR | bounded, local and separate from QCS; domain engines are phased work |
| Safety layer | read-only defaults, checked arithmetic and safety boundaries |
| PTFR | bounded fault-event cadence analysis and recovery decisions | caller-owned state; no kernel or hardware writes |
| RAS adapters | WHEA/ETW and EDAC ingestion plus evidence checkpointing | operating-system published data only |
| Placement adapter | current application-thread placement with restore snapshot | explicit opt-in; no processor hotplug |
| TRACE | context-bound measurement records |
| Language workbench | profile registry, bounded source scanner, target masks and inert toolchain plans |
| Tests | unit, regression and platform checks |

Flow: input → validation → bounded module → structured result → optional export. processor discovery and source inspection are read-only. GUI is Windows-only; portable core availability depends on platform APIs.


## MOS switch-level model

The C11 MOS model is a bounded leaf subsystem owned by Pytyliki. It represents ideal N-channel and P-channel switches and resolves connectivity against explicit VDD/VSS rails. It is deterministic and allocation-free within fixed node/device limits.

This subsystem is below Boolean-gate descriptions, but it is not an analog circuit solver. It does not calculate current, continuous voltage, capacitance, delay, leakage, temperature or transistor process effects. It never accesses physical hardware. See [MOS switch-level model v1](PHYSICAL_SWITCH_MODEL_V1.md).


## Processor Fabric v1

Processor Fabric is the bounded C11 aggregation layer for processor hierarchy, register/ISA/address-space references, resource edges, process pools and build artifacts. It validates parent and dependency graphs, aggregates the existing CPU Suite / processor / hardware-syntax / SystemArray / Iron Core catalogues, and emits deterministic advisory worker assignments. It uses caller-owned arrays and does not spawn work or change host scheduler, affinity, priority, register, clock, firmware or device state. See [Processor Fabric v1](PROCESSOR_FABRIC_V1.md).
