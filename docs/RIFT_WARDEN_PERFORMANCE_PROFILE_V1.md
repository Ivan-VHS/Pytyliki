# Rift Warden — bounded performance workload v1

**Status:** workload definition for Pytyliki's read-only measurement tools. Values below are test budgets, not measured results.

## Workload envelope

| Item | Expected / target | Measurement |
|---|---:|---|
| Simulation cadence | 60 ticks/s | verify tick count over a monotonic-clock interval |
| Nominal tick budget | 16.67 ms | p50/p95/p99 wall time for one C11 `dak_fusion_step` |
| Stress scenario | 5,000 deterministic ticks per seed | repeat across at least 20 seeds and compare final state digests |
| Input payload | 16-byte `DakFusionInput` ABI | static size check |
| State payload | 136-byte `DakFusionState` ABI | static size check |
| Render host | 8 ms p95 target for one UI paint on reference hardware | measure separately from simulation |
| Memory behavior | no per-tick heap allocation in the C11 core | allocation tracing around the bounded step loop |

## Scenarios

1. Idle orbit: no press/held flags, deterministic tick advancement.
2. Tether hold/release: short and maximum charge windows, then release.
3. Rhythm stress: one press each 48-tick beat, including near-window misses.
4. Attack pressure: align the player with the Warden's 36-tick attack angle and test shielded/unshielded outcomes.
5. Encounter completion: six successful phase-locked strikes.
6. Long run: 5,000 ticks with a fixed seed and digest capture.

## Evidence format

Capture CPU model, core count, ISA flags, OS build, compiler/version/flags, build type, power mode, sample count, warm-up count and raw timing distribution. Report the hardware-dependent results as measurements, not portable guarantees.

Pytyliki is an observer here: this profile does not request CPU pinning, frequency/voltage changes, driver changes, process priority changes or other host administration.
