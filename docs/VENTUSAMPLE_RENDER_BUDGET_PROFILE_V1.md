# VentuSample offline render budget profile v1

**Domain owner:** VentuSample  
**Native measurement owner:** Pytyliki  
**Policy/orchestration owner:** Reaper  
**Maturity:** function-first source contract; checked arithmetic intrinsics are verified by the current source frontend, but this source is not yet executed or lowered to native code.

## Scope

The example examples/function-first/ventu_render_budget.ptl provides bounded, pure helpers for estimating the byte footprint of interleaved audio frames:

| Format | Bytes per stereo frame |
|---|---:|
| Float32 | 8 |
| PCM24 | 6 |
| PCM16 | 4 |

The helpers return result_u64 through checked.mul_u64, so overflow is represented through the existing result contract rather than wrapping. An optional telemetry function accepts an explicit telemetry_sink; it records only frame count and sample-rate metadata.

## Boundary

This does not process PCM, select SIMD kernels, open audio devices, load plug-ins, allocate render buffers or run inside an audio callback. The current Pytyliki frontend checks function signatures and effect declarations but does not execute functions or emit object code. VentuSample remains the authoritative audio implementation; any future Pytyliki acceleration must pass numeric, audio, ABI, performance and output-parity tests before promotion.

## Check

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki-source-check
./build/pytyliki-source-check examples/function-first/ventu_render_budget.ptl
~~~
