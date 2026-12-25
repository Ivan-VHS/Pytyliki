# Ventu render-host measurement profile — Pytyliki boundary

This example provides a bounded, function-first Pytyliki source contract for generic host measurement settings that may later be used when benchmarking VentuSample's offline render workload.

It deliberately contains no audio buffers, waveform operations, DSP kernels, sample generation, MIDI, plug-in code, device access or callback implementation. Those remain owned by VentuSample.

## Declared bounds

- Sample-rate field: 8–192 kHz.
- Measurement block: 64–8192 frames.
- Warm-up: 1–64 runs.
- Measured repetitions: 5–100.
- Working set: 4 KiB–1 GiB.
- Measurement repetitions and sample counts are checked independently.

## Maturity

This is a Pytyliki function-first source example. The repository's current frontend supports a bounded parse/type/effect subset and does not imply a complete Pytyliki compiler, native code generation, a physical audio backend, or a real benchmark runner. A future integration must collect generic processor and memory evidence through Pytyliki's existing measurement services, then export a versioned evidence receipt. VentuSample may use that receipt to choose a render strategy, but no performance score may change render output semantics or creative parameters automatically.
