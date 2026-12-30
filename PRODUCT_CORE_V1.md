# Pytyliki — Processor Evidence Workbench

**Signature feature:** turn a host snapshot into bounded, reproducible processor evidence—capability profile, measurement plan, workload, evidence receipt and compatible comparison.

## The recognizable workflow

**Host Snapshot → Capability Profile → Measurement Plan → Bounded Workload → Evidence Receipt → Comparison.**

Discovery, measurement and interpretation share one portable C11 core. A result may be inconclusive; unknown hardware facts stay unknown.

## The product's defining modules

- **Atlas:** stable CPU topology, instruction-set, cache and platform facts.
- **Probe:** short-lived, source-attributed observations.
- **Gauge:** bounded CPU, memory and numerical measurement.
- **Runbook:** versioned workload, warm-up, repetitions, affinity and stop policy.
- **Receipt:** inputs, host profile, clock source, validity and result provenance.
- **Compare:** statistical comparison of compatible receipts.
- **Workbench / CLI:** alternative views over the same C11 measurement core.

These are cohesive modules inside one product, not separate tools with competing measurement rules.

## Canonical implementation authority

- [System architecture](ARCHITECTURE.md) — single evidence chain and ownership.
- [Unified project contract](docs/UNIFIED_PROJECT_CONTRACT.md) — capability, interface, safety and validation inventory.
- [Project Atlas](PROJECT_ATLAS.md) — repository map.

## Ownership boundaries

Pytyliki owns processor discovery and bounded performance evidence. OPlague owns device and driver evidence; DAK owns privileged OS/kernel behavior; Reaper owns language semantics; VentuSample owns all audio/DSP. Consumers exchange versioned artifacts and do not duplicate probes.

## Verification

`cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON`, `cmake --build build --parallel`, and `ctest --test-dir build --output-on-failure`.

This file is the product identity card; the C11 implementation, tests and project-contract validator remain authoritative.
