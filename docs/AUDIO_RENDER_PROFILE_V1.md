# Pytyliki Audio Render Profile v1

The audio render profile is a bounded native capability recommendation for
hosts such as VentuSample. It converts an already collected
`pl_processor_snapshot`, optional ARM capability evidence and an explicit
scratch-memory budget into a conservative render profile.

## What it does

- Selects a vector-width hint only from CPU/OS capabilities already reported by
  the processor scanner (or an explicit NEON capability snapshot).
- Keeps interactive preview work single-threaded.
- Recommends bounded parallelism only for independent offline variations.
- Reserves a conservative memory share when available-memory telemetry exists.
- Marks vector dispatch as requiring host-side verification.
- Preserves deterministic processing within each independently rendered
  variation.

## What it does not do

This module does not allocate buffers, create worker threads, execute SIMD
instructions, change CPU affinity, touch audio devices, write files or
authorize hardware access. A vector hint is not evidence that the host has
compiled a matching kernel. The consuming host must still verify its own
compiled dispatch table and runtime support.

The interface is C11 and is owned by Pytyliki's existing native systems layer.
It does not claim a complete Pytyliki-language compiler or audio DSP runtime.
