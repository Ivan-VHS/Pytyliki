# DAK OS game-session resource probe v1

**Owner:** Pytyliki — read-only systems inspection and bounded measurements.  
**Consumer:** DAK system-layer game-session broker.  
**Schema:** `DAK_GAME_SESSION_USAGE_V1.schema.json`.

## Scope

Pytyliki supplies observational evidence for the resource counters used by a DAK game-session lease: resident memory, surface allocation, CPU time per simulation tick and worker count. It does not create, launch, suspend, reprioritize, terminate or otherwise control the game process. The trusted DAK service supervisor owns enforcement and revocation.

## Evidence contract

A usage sample is bound to `session_id`, `session_generation`, `authority_epoch` and `tick_id`. A sample from an older generation or authority epoch is stale and must not be applied to the current session. Counters are unsigned integers with explicit units:

- resident memory and surface allocation: bytes;
- CPU consumption: microseconds per 60 Hz simulation tick;
- worker count: active engine workers.

The DAK v1 policy thresholds are 1 GiB resident memory, 128 MiB surface memory, 16,666 microseconds CPU per tick and 16 workers. The telemetry schema deliberately allows observations above those thresholds so over-budget use remains measurable instead of being clipped by validation. A reading above a threshold is evidence for the trusted host to enforce its own policy; it is not a command to Pytyliki to kill or modify the process.

## Trust boundary

A process-reported counter is advisory unless obtained from a trusted OS accounting provider. Device inventory and GPU capability discovery are evidence, not proof that a GPU context or driver is safe to activate. No raw device handle, kernel authority or audio-device capability is returned to the game.

## Validation

The accompanying JSON Schema rejects unknown properties, missing identity fields, invalid generations, negative counters and values beyond the DAK lease ceiling. Evidence provenance and provider trust are kept explicit; the schema does not certify the provider itself.
