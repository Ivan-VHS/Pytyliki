# FrameForge host integration

**Owner:** Reaper for policy; DAK for the native renderer.  
**Pytyliki role:** optional bounded host characterization only; no second renderer is introduced.

FrameForge may consume a versioned, read-only host profile for CPU architecture, memory bounds and supported native compute capabilities. A capability is usable only after Pytyliki has measured or qualified it for the current host. A catalogue label or CPU feature bit alone is not a GPU/image-codec qualification.

The v1 studio remains correct with its portable C11 evaluator and Qt CPU raster path. SIMD, parallel rendering and hardware encoders are separate backends requiring exact output-parity tests, cancellation bounds and target evidence. No frequency, voltage, firmware, device or driver mutation is permitted by this integration.
