# Read-only Windows telemetry projection

The subsystem accepts host-supplied Windows counters and produces a normalized, read-only view for downstream tooling.

## Contract
- CPU utilization is computed from deltas of idle, kernel and user 100-nanosecond counters. Counter resets, invalid snapshots, overflow and zero-duration intervals return an unknown result.
- Physical-memory and commit pressure are separate values; neither is inferred from the other.
- The input snapshot is supplied by a trusted native host adapter. This module does not query Windows APIs itself.
- History is bounded by a caller-provided positive capacity.
- No process, service, driver, device, firmware, network or kernel state is changed.

## Integration boundary
The existing native instrumentation remains the source of host evidence. Reaper owns deterministic validation, aggregation and report projection only. This is not a replacement for the repository's existing processor metrics, processor intelligence or system monitor.

## Validation
The Reaper contract test covers CPU deltas and resets, memory and commit projections, pressure bands, and bounded history. The Reaper interpreter was not available in the preparation environment; CI must execute the test.
