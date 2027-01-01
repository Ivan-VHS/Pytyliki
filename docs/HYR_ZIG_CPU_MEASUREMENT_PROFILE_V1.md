# HYR Zig CPU measurement profile

**Task:** `2027-01-01-hyr-zig-native-profile`  
**Owner role:** Pytyliki — C11 diagnostics and read-only hardware measurement.

## Contract

Pytyliki owns measurement and target provenance; it does not own HYR simulation behavior. A future Zig conformance benchmark must:

- run as an ordinary user process and never change CPU, power, affinity, firmware or driver settings;
- report compiler version, target triple, CPU identity source, sample count, median and p95 duration;
- separate cold-start measurements from warmed steady-state measurements;
- identify the exact HYR commit and test case;
- mark missing hardware fields as unknown rather than infer or fabricate them.

Use integer nanoseconds and bounded sample counts. The output must be parseable without a Python interpreter; the native diagnostics consumer remains C11. Do not turn a synthetic benchmark into a measured hardware result.

## Acceptance

The benchmark is admitted only after the Zig test command succeeds, the target provenance is attached, and a C11-side fixture rejects malformed or incomplete records. This profile defines a future measured run; it is not evidence that one has already occurred.

## Additional runtime-expansion workloads

The C17 HYR expansion adds six deterministic targets that should be included in the CPU profile:

1. Submit a fixed event sequence to `hyr_input_consume_tick`, recording queue depth, accepted/rejected events and the final normalized frame digest.
2. Advance a fixed two-fighter move fixture through `hyr_combat_tick`, recording event count and final state digest for hit, block and clash scenarios.
3. Run `hyr_ai_choose` with fixed features and seed, recording action ID and PRNG state after tie-breaking.
4. Emit and advance a fixed particle batch with `hyr_particles_step`, recording active count and sorted draw-list digest.
5. Build and execute a fixed `hyr_system_plan`, recording system order, batch count and completion receipt.
6. Run a fixed camera target sequence, recording Q16.16 position/zoom and shake sequence.

Use identical tick rate, input events, seeds, compiler flags and runtime commit. Report the exact fixture digest before timing. These workloads are CPU reference measurements; they do not qualify a GPU provider or a production network service.
