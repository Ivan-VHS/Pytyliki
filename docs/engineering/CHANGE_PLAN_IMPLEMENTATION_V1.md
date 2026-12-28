# Repository change-plan implementation — wave 1

**Date:** 2026-12-28  
**Branch:** `maintenance/plan-wave-1-20261228`  
**Scope:** Read-only host discovery and bounded measurement integrity.

## Ownership boundaries

Pytyliki owns CPU topology, memory and reported ISA characterization, bounded compute/benchmark workloads, TRACE/report serialization and the Embedded C Workbench. It does not own the OS kernel, live driver changes or a physical hardware-programmer path.

## Wave 1 acceptance

- [ ] Represent missing or unknown host fields as unknown; do not infer unsupported hardware from failed probes.
- [ ] Keep host discovery read-only and isolate failures per data source.
- [ ] Bound benchmark dimensions, allocation sizes, iteration counts and arithmetic before starting work.
- [ ] Verify measurement checksums and record host/run context with report version.
- [ ] Round-trip `pytyliki.report.v1` and reject unsupported schema versions with an explicit diagnostic.
- [ ] Report unavailable Embedded C toolchains with executable path, version/probe result and exit status.

## Existing clean-build verification

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

## Explicit non-goals

Embedded MMIO/DMA examples remain test models until a separately documented and qualified hardware path exists. Reports describe observed host facts; they are not hardware certifications.
