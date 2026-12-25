# Native GPU providers and software compute v2

**Primary owner:** Pytyliki native runtime  
**Policy owner:** Reaper (.rpr)  
**OS broker owner:** Duck  
**Read-only evidence owner:** OPlague

## What is implemented

### CPU software backend

The portable target pytyliki_softgpu now includes:

- runtime CPU feature discovery for SSE2, AVX2 and NEON;
- AVX2 vector-add code isolated from the baseline object and entered only after runtime feature detection;
- bounded parallel range dispatch using native Windows threads or POSIX threads;
- parallel F32 vector addition and matrix multiplication;
- RGBA8 triangle rasterization with interpolated colour/UV, nearest and bilinear texture sampling, clamp/repeat addressing, scissor clipping, optional depth test/write and straight-alpha compositing;
- a CUDA-style CPU host-kernel compatibility subset with bounded allocations, checked copy direction and parallel one-dimensional callback dispatch.

The worker dispatcher is per-command and creates a bounded set of workers. It is not a persistent background service. Callbacks submitted to the CUDA-style host-kernel path must be thread-safe and must not assume CUDA warp, barrier, shared-memory or device scheduling semantics.

### NVIDIA CUDA Driver API provider

When CMake finds the NVIDIA CUDA Toolkit and its Driver API library, the optional target pytyliki_softgpu_cuda_driver is built. It uses the installed NVIDIA driver to:

- initialize CUDA and select a physical CUDA device;
- read the device name, compute capability, multiprocessor count and total device memory;
- create a CUDA context;
- allocate/free actual CUDA device memory;
- copy buffers between host and device memory;
- load a user-supplied PTX module and launch a named kernel.

This is a native CUDA Driver API integration, not a reimplementation of the CUDA Runtime ABI. PTX must be supplied or compiled separately with a compatible NVIDIA toolchain. The CPU compatibility subset does not load PTX and its allocation space is ordinary process RAM.

### Vulkan provider

When Vulkan headers and a loader are found, pytyliki_softgpu_vulkan can:

- create a Vulkan instance and select a physical device;
- inspect device type, vendor/device IDs, queue support and memory heaps;
- create a logical device;
- create buffers backed by a selected Vulkan memory type, preferring device-local memory;
- upload/download data through host-visible staging buffers and a real Vulkan command submission.

A Vulkan CPU implementation such as Mesa lavapipe is reported as cpu_software, not as an accelerated physical GPU. device_local_heap_bytes is the advertised device-local heap capacity, not a real-time free-memory budget. Vulkan transfers in this increment are blocking and wait for the selected queue to become idle.

### Direct3D 12 provider

On Windows, pytyliki_softgpu_d3d12 uses DXGI and Direct3D 12:

- enumerate a hardware adapter, or explicitly open the WARP software adapter;
- create a D3D12 device, direct command queue and fence;
- allocate committed default-heap buffers;
- upload/download through staging resources and command-list copies;
- query the local video-memory budget and current usage through DXGI when the adapter exposes that interface.

WARP is a software rendering adapter, not physical GPU hardware. Its availability depends on Windows Graphics Tools / the installed platform components. This backend currently provides device/resource/transfer operations; it does not yet provide a complete swapchain, shader compiler, graphics pipeline or general compute pipeline.

## Probe and verification

Build the default portable CPU backend:

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

The optional providers are detected by CMake. The probe reports what was compiled and what was actually discovered:

~~~sh
./build/pytyliki-gpu-probe
~~~

On Windows, run build\Release\pytyliki-gpu-probe.exe.

The probe writes a single JSON object using schema pytyliki.gpu-backend-inventory.v1. It does not install drivers, change clocks, reserve VRAM or modify device state. Provider smoke tests use a skip result when the optional device is not present.

## Resource and memory semantics

- CPU software allocations are process RAM and are tracked against the caller-supplied software budget.
- CUDA allocations use CUDA device memory returned by the NVIDIA driver.
- Vulkan buffer allocations use the selected Vulkan physical device's advertised memory types/heaps.
- D3D12 committed resources use the chosen DXGI adapter's D3D12 heap implementation; the upload/readback staging buffers are host-visible resources.
- A reported memory heap size or video-memory budget is not a promise that the same number of bytes can be allocated. The native API remains authoritative for each allocation.
- No backend maps arbitrary physical addresses, performs direct MMIO/DMA, changes clocks/voltage, installs a kernel driver or bypasses the installed vendor driver.

The operating system must broker access to native API handles. A Reaper policy result is not an authorization token. The Duck host/kernel validates the process identity, capability grant, resource generation, range and device state before forwarding a request.

## Current maturity and remaining work

Implemented in this increment: CPU SIMD dispatch, bounded parallel compute, depth/blend software rasterization, CPU CUDA-style host callback compatibility, optional CUDA Driver API PTX launch, Vulkan device-local buffers and transfer, Direct3D 12/WARP buffers and transfer, provider inventory probe and provider smoke tests.

The CPU raster pipeline currently uses screen-space triangles and affine UV interpolation. It is not a complete programmable shader machine and does not yet implement homogeneous clip-space transforms, perspective-correct interpolation, stencil, MSAA, mipmapping, render-to-texture barriers or a complete graphics API compatibility layer.

Still required before claiming a complete GPU stack:

1. Vulkan shader/pipeline creation, descriptor sets, render passes/dynamic rendering, graphics/compute dispatch, fences/semaphores and presentation/swapchain integration.
2. Direct3D 12 root signatures, shader bytecode, graphics/compute PSOs, descriptor heaps, command-list lifecycle, fences and swapchain/present.
3. PTX compilation/validation policy, CUDA stream/event support, async transfers, device reset/loss recovery and broader CUDA runtime coverage.
4. A persistent worker pool, SIMD matrix kernels, tiled rasterization, texture sampling, clipping, culling, stencil and more complete blend modes.
5. Duck's native GPU service/driver-provider registration, process-owned handles, capability enforcement, device-loss handling and end-to-end compositor integration.
6. Hardware testing on supported NVIDIA/AMD/Intel systems and Windows/Linux builds, with benchmark and conformance artifacts. A source file or SDK detection alone is not hardware qualification.

## Provider references

- Vulkan memory model and device-local heaps: https://docs.vulkan.org/spec/latest/chapters/memory.html
- Direct3D 12 WARP software adapter: https://learn.microsoft.com/en-us/windows/win32/direct3darticles/directx-warp
- DXGI adapter memory budget query: https://learn.microsoft.com/en-us/windows/win32/direct3ddxgi/dxgi-1-4-improvements
- CUDA Driver API: https://docs.nvidia.com/cuda/cuda-driver-api/
