# Pytyliki — Silicon Trace Architecture

## Product identity

**Pytyliki is a hardware-characterization and performance-evidence laboratory.** Its job is to discover the host's capabilities, run controlled workloads, measure what actually happened, and produce reproducible evidence. It is not a general utility warehouse, audio workstation, compiler, operating system, or driver installer.

The new organizing idea is **Silicon Trace**: every useful result follows one auditable chain:

`Host Snapshot → Capability Profile → Measurement Plan → Workload Run → Evidence Receipt`

## Domain vocabulary

| Canonical name | Responsibility |
|---|---|
| **Atlas** | Stable inventory of CPU topology, instruction sets, cache and platform facts. |
| **Probe** | Short-lived, source-attributed observations from the running host. |
| **Gauge** | Measurement engine for bounded CPU, memory and numerical workloads. |
| **Runbook** | Versioned benchmark plan: workload, warm-up, repetitions, affinity and stop conditions. |
| **Receipt** | Reproducible result containing inputs, tool version, host profile, timing source and validity notes. |
| **Compare** | Statistical comparison of compatible receipts, never a bare score leaderboard. |
| **Workbench** | CLI and desktop projections over the same domain services. |

These names describe responsibilities, not extra products or independent runtimes.

## Ownership boundaries

- **Pytyliki owns** processor discovery, benchmark design, measurement integrity, host profiles and performance evidence.
- **VentuSample owns** all audio generation, DSP, musical analysis and sample-production logic. Audio/genre/DSP modules currently present in Pytyliki are out of domain and should be retired or transferred only after dependency and test review.
- **Reaper owns** language semantics, compilation, IR and language tooling. Pytyliki supplies target facts; it does not host a second compiler.
- **OPlague owns** driver-package inspection and controlled device/driver lifecycle operations.
- **Duck owns** kernel policy and privileged hardware access. Pytyliki must not become a kernel control path.

No repository calls another repository's internal functions. Exchange versioned artifacts such as `hardware-profile.v1` and `benchmark-run.v1`; each consumer validates the schema and may reject stale or incomplete evidence.

## Runtime design

Keep measurement logic in a portable C11 core. The CLI and Workbench are adapters, not separate implementations. A run receives an explicit immutable host snapshot and a measurement plan; it does not read mutable process-global state throughout execution. Use domain types for Hz, bytes, frames, cycles and durations, with checked conversions.

Measurement validity is first-class: record monotonic-clock source, warm-up policy, sample count, affinity, observed throttling, background-load warnings and rejected samples. A benchmark may return **inconclusive**; it must never manufacture a confident result from poor conditions. Raw observations remain distinguishable from derived statistics.

## First vertical slice

1. Define and validate `hardware-profile.v1` and `benchmark-run.v1`.
2. Make Atlas produce one canonical profile from the existing processor discovery paths.
3. Route one CPU benchmark through Gauge and Runbook, emitting a Receipt.
4. Make CLI and Workbench display that same Receipt.
5. Add property/fuzz tests for schema validation, duration boundaries, repeatability and malformed measurement plans.
6. Inventory and retire out-of-domain features without deleting working code before downstream users and tests are mapped.

## Invariants

- A score is never detached from the workload and host evidence that produced it.
- Detection, measurement and interpretation are separate stages.
- No benchmark may run without explicit resource and time bounds.
- Missing hardware facts are represented as unknown, not guessed.
- Pytyliki remains useful offline and headless; the UI is optional.

This document defines the target architecture. It does not claim that every named layer is already implemented.


## Ivan-VHS portfolio architecture

This repository follows the [Ivan-VHS System Architecture v1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md). Its local layer and ownership map is recorded in [docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md](docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md), with the machine-readable profile at [.vhs/repository-architecture.v1.json](.vhs/repository-architecture.v1.json). These are architecture and path maps, not claims that every planned capability is already implemented.
