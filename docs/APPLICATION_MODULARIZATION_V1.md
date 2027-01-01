# Pytyliki — Application Modularization v1

**Product boundary:** C11 Processor & Systems Workbench  
**Portfolio task:** `2027-01-01-application-modularization`  
**Status:** canonical target map created; source migration is not yet claimed complete.

## User-facing product

Keep the complete Pytyliki experience intact. The user reaches a cohesive product through its canonical entry points: Native workbench application; CMake build and CTest entry points. Internal modules are implementation boundaries, not separately installed applications or fragmented user workflows.

## Canonical module ownership

| Module | Responsibility | Owns | Contract |
|---|---|---|---|
| `hardware-discovery` | Collect read-only CPU, memory and instruction-set facts; it does not administer or mutate the host. | CPU identity, memory topology, instruction-set capabilities | versioned hardware profile |
| `measurement` | Own explicit CPU, memory and matrix workload execution, measurement budgets and reproducibility metadata. | workload definition, measurement receipt | C11 benchmark API |
| `source-diagnostics` | Inspect source statically and emit stable diagnostic records without executing or rewriting inspected files. | diagnostic codes, source spans, analysis results | diagnostic result contract |
| `memory-lab` | Own bounded arenas, checkpoints, fixed-block pools and experiment results. | arena profile, checkpoint, pool experiment | memory experiment API |
| `workbench-shell` | Present the complete workbench and route user actions to canonical modules rather than reimplementing their behavior. | navigation, session state, command routing | workbench command API |
| `native-integrations` | Own opt-in adapters and versioned ABI boundaries for external toolchains without absorbing their authority. | integration configuration, ABI compatibility | versioned C ABI |

Implementation roots currently identified: `src/`, `config/`, `tests/`. The manifest `config/application-modules.v1.json` is the machine-readable module ownership map.

## Canonical data and compatibility

- APIs, ABI, schemas and stable identifiers stay canonical under their current owners.
- Domain data, project/workspace state, preferences and project history stay in the canonical stores described in the manifest: Versioned C ABI, diagnostic codes and native integration contracts remain canonical in the workbench contract set. Hardware discovery facts, bounded workload profiles, diagnostic findings and memory-experiment inputs/outputs remain owned by their domain modules. Workbench preferences and measurement defaults remain in the existing settings/configuration source; no per-tool settings forks. Measurement runs, diagnostic reports, project/workspace state and their existing history remain addressable by stable IDs. Hardware and benchmark results retain host, compiler, flags, workload and source-revision provenance.
- Old entry points are not renamed or deleted during the initial inventory. Exact legacy aliases will be added only after locating real callers and entry paths; none are guessed in this first map.
- Once identified, each old entry point becomes a thin facade to its canonical module. It must not own duplicate state or repeat implementation logic.

## Migration order

1. Inventory actual files, callers, settings stores, serialized formats, generated outputs and entry points.
2. Consolidate one responsibility at a time behind the module's canonical API.
3. Add compatibility facades and migrate internal callers in controlled batches.
4. Verify parity for normal, boundary, failure, persistence, restart and recovery behavior.
5. Remove superseded code and aliases only after every cleanup gate is evidenced.

## Cleanup is deliberately gated

Do not delete legacy implementation, user data, project files, settings or history in this phase. Old implementation code is removed only after no live callers remain, supported consumers have migrated, parity tests pass, rollback is proven, and build/CI/package/docs no longer reference it. Preserve Git provenance and record every retirement with successor module and verification evidence.

The portfolio-wide rules are maintained in [Reaper's modularization standard](https://github.com/Ivan-VHS/Reaper/blob/main/docs/APPLICATION_MODULARIZATION_PORTFOLIO_STANDARD_V1.md). The canonical manifest shape is defined by [application-modules.v1.schema.json](https://github.com/Ivan-VHS/Reaper/blob/main/schemas/application-modules.v1.schema.json).

## Existing local task-path compatibility

This repository's current local portfolio workflow still consumes `config/.portfolio/task.json`. It is retained as a temporary compatibility mirror of the canonical root `.portfolio/task.json`; its pre-migration content is archived under `config/.portfolio/history/`. Remove this path only after the workflow and all callers migrate and CI verifies the root path exclusively.
