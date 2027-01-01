# HYR CPU reference benchmark profile v1

**Purpose:** define reproducible, read-only target measurements for the standalone HYR C17 engine. Pytyliki owns processor inventory and measurement evidence; HYR remains the source of simulation/rendering behavior.

## Workloads

1. **Fixed-step baseline:** advance an empty world and a fixed set of seeded entities for a declared number of ticks.
2. **Entity pressure:** repeat at 16, 128 and 1,024 entities, or the actual supported capacity nearest each point.
3. **Draw-list build:** generate a stable draw list from a fixed scene; record command count and digest.
4. **CPU renderer:** render a deterministic sprite/texture scene into a caller-owned ARGB8888 surface at 320×180 and 640×360.
5. **Collision workload:** run the bounded supported AABB pair/contact path; do not describe the workload as a general physics benchmark.

The same fixture seed, runtime revision, compiler flags, surface pitch and input sequence must be used when comparing target machines.

## Evidence record

Capture repository commit, HYR source commit, OS/kernel, CPU model and feature flags, physical/logical core counts, memory capacity, compiler/version, CMake build type, sanitizer state, workload dimensions, tick count, command count, elapsed time, median/p95/p99, peak process memory and final state/draw-list digest.

All device discovery and timing are observational. Do not change affinity, clocks, power plans, scheduler settings or CPU topology as a side effect. Any optional tuning is a separately authorized experiment and must not be mixed into the baseline.

## Acceptance

- Repeat each workload enough times to report distribution, not only the fastest sample.
- Confirm state/draw-list digest equality before comparing timing.
- Report warm/cold-cache state and disclose thermal or power constraints where known.
- Separate compile-time and runtime measurements.
- Use target-specific regression budgets; do not make a noisy universal absolute-time CI threshold.
- Keep the benchmark headless and independent of a window manager or GPU driver.

## Boundary

This profile measures a CPU reference implementation. It does not certify a Vulkan/D3D/Metal/WebGPU backend, GPU residency, driver stability, hard real-time scheduling or production frame-time on machines not measured.
