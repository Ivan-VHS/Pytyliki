# HYR runtime v2 bounded benchmark profile

**Task:** `2027-01-01-hyr-reaper-runtime-expansion-v2`  
**Owner:** Pytyliki — C11 diagnostics and read-only system measurement.

## Workload matrix

| ID | Operation | Input shape | Required output |
|---|---|---|---|
| HYR-BM-01 | Fixed-step world advance | 1, 16, 64, 128 entities | ticks/s, p50/p95/p99 ns |
| HYR-BM-02 | AABB broad phase | sparse, clustered and dense distributions | candidate count, pair count, ns |
| HYR-BM-03 | Rollback snapshot capture/restore | 4, 16, 64 snapshots | bytes, capture/restore ns |
| HYR-BM-04 | Draw-list build | 64, 1,024, 16,384 sprites | commands/s, stable digest |
| HYR-BM-05 | CPU reference render | 640x360, 1280x720 | frames/s, pixel digest |
| HYR-BM-06 | Asset dependency validation | 32, 256, 2,048 assets | nodes/s, cycle detection |
| HYR-BM-07 | Frame-graph topological order | 16, 64, 256 passes | passes/s, graph digest |
| HYR-BM-08 | Utility-AI selection | 8, 64, 256 actions | choices/s, evaluated count |

## Measurement receipt

Every receipt includes HYR commit SHA, compiler/version/flags, target triple, CPU model source, OS/kernel, workload seed, warm-up count, sample count, p50/p95/p99 and output digest. Use monotonic high-resolution time and a bounded sample buffer.

The harness must not change CPU governor, affinity, firmware, driver settings or power policy. Report unavailable metadata as unknown. Synthetic fixtures are not hardware measurements.

## Acceptance

- C11 fixture reader rejects malformed fields and non-monotonic samples.
- Same commit and fixture seed produce the same logical output digest.
- Timings may vary; no performance threshold is asserted before a named-target baseline exists.
- The native benchmark executable has no Python runtime dependency.
