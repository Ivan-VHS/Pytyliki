# DAK Shell integration contract

**Repository:** `Ivan-VHS/Pytyliki`
**Status:** scoped integration contract added on the DAK Shell cross-platform feature branch; runtime adapter acceptance remains tied to the evidence listed below.

## Contribution

**Role:** read-only-hardware-evidence.

**Surface:** Mora System Center and cross-platform diagnostics cards.

## Exposed capability scope

- CPU logical-core topology
- physical memory total and available memory where exposed by the existing C11 provider
- bounded host identity/build metadata

**Platform scope:** Windows 10/11, Linux, macOS.

**Authority model:** read-only.

## Verification commands

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Explicit non-goals

- No invented CPU utilization, temperature or benchmark samples
- No privileged device writes
- Mobile support remains limited to the existing scoped adapter contract

## Integration rule

DAK Shell consumes only a versioned public contract and a host adapter that has passed its own tests. This document does not claim that an unfinished adapter, platform port, runtime integration or release artifact already exists. Update this contract together with implementation and test evidence when the exposed scope changes.