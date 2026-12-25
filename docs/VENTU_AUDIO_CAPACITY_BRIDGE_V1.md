# Ventu offline-render capacity bridge

**Source:** examples/function-first/ventu_audio_capacity.ptl  
**Language:** Pytyliki Core function-first subset v1  
**Scope:** pure checked byte-size arithmetic only

The three source functions calculate an interleaved frame stride, one audio block's payload size, and a bounded ring's total storage size. Each multiplication uses the checked u64 intrinsic and returns result_u64, so overflow is represented as a fallible result rather than silent wraparound.

This is intentionally not a DSP implementation. Pytyliki remains the owner of generic native resource contracts, bounded task capacity and system measurements; VentuSample remains the owner of audio buffers, sample decoding, DSP, devices, plug-ins and rendering.

## Maturity boundary

The current Pytyliki Core frontend parses and type/effect-checks this function-first source subset. The source-level bootstrap is not yet a complete native code generator or executable runtime for every intrinsic. These functions are therefore a checked source contract, not proof that Ventu has a new runtime allocator or parallel render worker.

The existing Pytyliki C11 backend runtime is fixed-capacity and cooperative. It does not create threads, pre-empt running callbacks, perform audio processing or guarantee hard real-time scheduling. Any future Ventu adapter must keep all allocation and budget admission outside the audio callback and must use a separately tested native ABI.
