# HYR native provider qualification — Pytyliki v2

**Owner:** Pytyliki native validation and diagnostics  
**Consumer:** HopeYouRise (HYR)  
**Status:** qualification contract and test plan; no GPU device provider is claimed.

## Scope

Pytyliki validates provider descriptors and integration data before a trusted DAK host can use a graphics, asset or compute provider. It does not create a graphics device, open a window, submit GPU work, install drivers or acquire privileged handles.

## Qualification records

A provider candidate must identify:
- ABI major/minor and descriptor byte size;
- target OS, architecture, ABI and backend API;
- provider/driver/device generation;
- supported resource formats, usage flags, limits and alignment;
- synchronization and presentation capabilities;
- shader compiler identity/version where applicable;
- device-loss and shutdown behavior;
- module provenance and trust decision.

All sizes, offsets, alignments and aggregate budgets are checked with overflow-safe arithmetic. Unknown flags, stale generations, unsupported formats and inconsistent capability claims fail closed.

## ECS boundary

The new HYR archetype/chunk API is an engine storage/query feature, not a device capability. Pytyliki may validate its ABI layout, component descriptor bounds, chunk budgets, stale entity generations and conformance fixtures. It must not become a second authoritative ECS for HYR or DAK.

## Test matrix

Positive, negative and boundary tests cover malformed descriptor sizes, ABI-major mismatch, unknown flags, integer overflow, invalid alignment, stale backend generation, unsupported resource usage, budget exhaustion, invalid shader/compiler identity and shutdown with outstanding handles.

A successful validator suite is only contract evidence. GPU qualification still requires the actual DAK provider, target SDK, physical/virtual device smoke test and captured backend diagnostics.
