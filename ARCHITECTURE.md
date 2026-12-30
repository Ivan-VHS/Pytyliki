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

- Keep the portable measurement core authoritative; CLI, Workbench and platform-specific probes are adapters over the same measurement contracts.
- Give each measurement, host-fact and evidence concept one owning module and one canonical schema. Do not duplicate algorithms in a UI, CLI or optional language adapter.
- Keep privileged or platform-specific observation at explicit adapter boundaries. An adapter may collect facts; it must not silently change the evidence model or invent unavailable hardware facts.
- Compose the product through the existing top-level CMake graph. Build shared source once, expose cohesive library targets, and keep optional frontends or platform adapters outside the mandatory core.
- Consolidate only after caller and fixture inventory, behavior-parity tests and evidence-format compatibility are established. Never merge distinct measurement modules into a giant source unit.

A monolithization change is complete only when core tests, adapter contract tests and deterministic receipt comparisons pass, and the same measurement plan produces compatible evidence through every supported frontend.


## Implementation map and verification evidence

**Document status:** architecture reference for the native C11 measurement product. The table links representative implementation and test entry points; it is not a blanket maturity claim for every subsystem.

| Concern | Implementation | Test or validation source |
|---|---|---|
| ABI layout and host-facing structure checks | [src/abi_layout.c](src/abi_layout.c), [src/abi_layout.h](src/abi_layout.h) | [tests/test_abi_layout.c](tests/test_abi_layout.c) |
| Power and platform observations | [src/aether_power.c](src/aether_power.c) | [tests/test_aether_power.c](tests/test_aether_power.c) |
| Checked arithmetic used by low-level paths | [modules/checked](modules/checked/) | [tests/asm/x86_64/test_checked_add.c](tests/asm/x86_64/test_checked_add.c) |
| Native build and test composition | [CMakeLists.txt](CMakeLists.txt) | [tests/README.md](tests/README.md) |

The normal native build entry point is:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The linked paths were checked in the repository tree on 2026-12-30. This documentation change did not execute the test suite; path existence is not a passing test result. Use CI evidence for the exact commit and platform when making a release claim.

## Operational limits and failure handling

- **Unknown host facts:** preserve them as unknown. Do not replace missing topology, cache, ISA or sensor data with inferred values.
- **Invalid or overflowing input:** reject checked conversions and out-of-range workload parameters before starting a measurement.
- **Incompatible comparisons:** do not compare receipts whose workload, units, host profile or measurement configuration differ materially.
- **Interrupted or contaminated runs:** retain the reason and mark the result inconclusive or invalid rather than presenting it as a completed benchmark.
- **Authority boundary:** an observation, a validated control plan and a host configuration change are three different operations. Pytyliki's measurement path does not itself apply privileged CPU, affinity or device settings.

The following flow describes the intended evidence path; an arrow into the rejection branch means the run must stop before a result is published.

```mermaid
flowchart TD
    A[Host snapshot] --> B[Validate capabilities and bounds]
    B -->|valid| C[Run bounded workload]
    B -->|unknown or invalid| X[Reject or mark inconclusive]
    C --> D[Create evidence receipt]
    D --> E[Check comparability]
    E -->|compatible| F[Compare measurements]
    E -->|incompatible| X
```

For implementation changes, update the source, the closest focused test and the receipt/measurement documentation together. Keep platform-specific observations and optional adapters outside the portable measurement contract.
