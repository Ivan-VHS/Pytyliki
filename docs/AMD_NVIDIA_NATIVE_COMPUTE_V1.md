# AMD and NVIDIA native compute integration v1

## Ownership and privilege boundary

Pytyliki owns user-space native accelerator providers and the CPU reference
path. Reaper owns workload policy and backend selection. Duck owns process
identity, capability grants, generation-qualified resource handles, quotas and
device-loss containment. OPlague publishes read-only device evidence.

CUDA and HIP libraries are never linked into the freestanding Duck kernel.
The kernel receives only validated requests through its trusted host adapter.
A Reaper route is not an authorization token.

## Stable native status codes

The shared C11 status enum includes `PL_SG_ERR_DEVICE` and `PL_SG_ERR_UNSUPPORTED`, used by both optional CUDA and HIP providers. This keeps provider failures distinguishable from caller argument errors, capacity failures and memory-budget exhaustion.

## Provider coverage

| Vendor/API | Native object | Current adapter boundary |
|---|---|---|
| NVIDIA CUDA Driver API | PTX/cubin | Device discovery, allocation/free, host/device copy, module loading, bounded launch and synchronization |
| AMD ROCm HIP | HIP-Clang code object (.hsaco) | Device discovery, allocation/free, host/device copy, module loading, bounded launch and synchronization |
| CPU reference | Native host code | Portable fallback; never reported as physical GPU acceleration |

The providers build only when their SDK headers and runtime/driver library are
found. CMake does not download an SDK or install/replace a driver. AMD code
objects must be compiled for a matching AMD GPU architecture with the ROCm
toolchain; the HIP module adapter does not load NVIDIA PTX.

## Build and inspect

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
./build/pytyliki-vendor-gpu-probe
~~~

Hardware round-trip tests return CTest's explicit skip code when the vendor
runtime or physical device is unavailable. A skipped hardware test is not a
qualification pass.

## AMD ROCm workload adapters

HIP is the narrow device/module boundary. Workload libraries remain optional:
rocBLAS/rocBLASLt for dense linear algebra, MIOpen for neural-network
primitives, rocFFT/rocRAND for spectral and stochastic workloads, rocSPARSE
for sparse operators, RCCL for multi-GPU collectives, and rocprofv3/Omniperf
for profiling. Add each only behind a dedicated option and conformance suite.

## NVIDIA workload adapters

CUDA is the native device/module boundary. Optional higher-level adapters can
use cuBLAS/cuBLASLt, cuDNN, TensorRT, Triton Inference Server and Nsight
Systems/Compute. TensorRT, cuDNN and Triton are user-space inference/serving
components, not kernel dependencies.

## Qualification boundary

The inventory probe opens a runtime context but does not change clocks,
voltage, power limits, fan curves, firmware or driver state. No direct MMIO,
raw DMA, arbitrary physical-address mapping or privileged firmware operation
is exposed here. An SDK-backed build proves only compilation; a device probe
proves discovery; a round-trip test proves only the tested transfer operation.
Kernel execution, concurrency, reset/loss recovery, multi-GPU topology and
performance parity require separate hardware tests and measurements.
