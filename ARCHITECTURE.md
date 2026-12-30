# Pytyliki — System Core

**Pytyliki** is a hardware-characterization and performance-evidence laboratory. Its single evidence chain is:

```text
Host Snapshot → Capability Profile → Measurement Plan
              → Bounded Workload → Evidence Receipt → Comparison
```

It is not an operating system, general utility warehouse, compiler, audio workstation or privileged device controller.

## Compact measurement model

| Core part | Responsibility |
|---|---|
| **Atlas** | Stable CPU topology, instruction-set, cache and platform facts. |
| **Probe** | Short-lived, source-attributed observations. |
| **Gauge** | Bounded CPU, memory and numerical measurement engine. |
| **Runbook** | Versioned workload, warm-up, repetitions, affinity and stop policy. |
| **Receipt** | Inputs, tool version, host profile, clock source, validity and results. |
| **Compare** | Statistical comparison of compatible receipts. |
| **Workbench / CLI** | Optional views over the same portable C11 measurement core. |

## Measurement contract

A run consumes an immutable host snapshot and explicit measurement plan. Use typed units and checked conversions for Hz, bytes, cycles and durations. Record monotonic clock source, warm-up, sample count, affinity, throttling, background load and rejected samples. Results may be **inconclusive**; missing hardware facts stay unknown, never guessed. Raw observations remain separate from derived statistics. Comparisons reject incompatible workloads instead of producing misleading leaderboards.

Keep the tool useful offline and headless. UI and OS adapters are optional and do not own measurement semantics.

## Product and ownership

The Workbench combines inventory, controlled probes, benchmark plans, results, receipt review and export. Pytyliki owns processor discovery, benchmark design, measurement integrity, host profiles and performance evidence. **VentuSample owns all audio/DSP**; Reaper owns language/compiler semantics; OPlague owns device/driver lifecycle; DAK owns privileged kernel and hardware access. Exchange versioned artifacts such as `hardware-profile.v1` and `benchmark-run.v1`; validate schema and freshness at each consumer.

## Verification and invariants

Require bounds, cancellation, validity and repeatability tests; fuzz schema parsing and malformed plans; cross-check statistics against deterministic fixtures.

- Scores stay attached to workload and host evidence.
- Detection, measurement and interpretation remain separate.
- Every workload has explicit time and resource bounds.
- No audio/DSP modules belong in this repository.
- Hardware access remains diagnostic; no privileged control path.


## Modular-monolith realization contract

Pytyliki is one measurement-evidence product with one authoritative C11 measurement core. The named parts in the compact model (Atlas, Probe, Gauge, Runbook, Receipt and Compare) are cohesive modules in that product, not separately deployable products or competing implementations.

This document defines the target architecture. It does not claim that every named layer is already implemented.


## Ivan-VHS portfolio architecture

This repository follows the [Ivan-VHS System Architecture v1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md). Its local layer and ownership map is recorded in [docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md](docs/IVAN_VHS_SYSTEM_ARCHITECTURE_V1.md), with the machine-readable profile at [.vhs/repository-architecture.v1.json](.vhs/repository-architecture.v1.json). These are architecture and path maps, not claims that every planned capability is already implemented.
