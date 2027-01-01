# Pytyliki — System Core

**Canonical graph:** `.architecture/system-core.v1.json`  
**Schema:** `.architecture/system-core.v1.schema.json`  
**Validation:** `python tools/validate_system_core.py`

The manifest contains the migrated architecture register as subsystem-owned requirement groups, including the 100-item cross-repository architecture register and the Pytyliki low-level C11 requirements. Original acceptance, status and evidence data remain attached to their owning modules; this is traceability, not a completion score.

This repository is organized as a domain-owned modular monolith. The composition root coordinates the subsystems below; it does not reimplement their algorithms or absorb responsibilities owned by another project.

## Composition root

`composition` is the sole declared composition entrypoint. Every subsystem must be reachable through its dependency graph; cyclic dependencies are rejected.

## Owned subsystems

### `target-contract`

Target identity, ABI widths, hardware profile and measurement context.

Sources: `src/core.c`, `src/core.h`

Verification: `asm-gate/tests/test_kernel_add.c`
### `memory-kernel`

Bounded memory and allocation primitives with explicit capacity failure.

Sources: `src/embedded_kernel.c`, `src/iron_core.c`

Verification: `automation/reaper/memory_arena_tests.rpr`
### `device-boundary`

Read-only hardware rules, MMIO/DMA admission and target-qualified access.

Sources: `src/hw_rules.c`, `src/hw_rules.h`

Verification: `automation/reaper/test_china_hardware_profile_v1.rpr`
### `processor-services`

Processor topology, measurement and bounded telemetry contracts.

Sources: `automation/reaper/processor_kernel.rpr`, `automation/reaper/sysmon_pulse_core.rpr`

Verification: `automation/reaper/telemetry_budget_tests.rpr`

## Lifecycle and evidence

Initial state: `cold`. Readiness is granted only after required dependencies complete their own initialization and verification. The validator checks module identity, dependency closure, cycle freedom, lifecycle references and the existence of every declared source and test file.

## Architecture authority

The system-core graph is the active source of subsystem ownership, dependency order, lifecycle and evidence references. Older numbered catalogues and rule registers are historical input, not independent backlogs or completion scores. A future capability belongs in the owning subsystem with a versioned contract and executable verification; it is not added as another top-level checklist item.

## Boundaries

- The composition root orchestrates owned modules; it does not duplicate their domain algorithms.
- Cross-repository capabilities are consumed through versioned contracts and explicit adapters, never shared mutable state.
- A declared capability is not evidence of execution, hardware access, safety, or production readiness.
