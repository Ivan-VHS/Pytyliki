# Pytyliki Software GPU Runtime v2

**Native owner:** Pytyliki · **Policy owner:** Reaper · **Evidence inspector:** OPlague

## Purpose and truth boundary

This is a bounded CPU software-device runtime that extends the existing scalar \`pytyliki_softgpu\` reference library. The selected GPU model is a compatibility/profile target, not a claim that a CPU becomes an NVIDIA or AMD device. The runtime executes on ordinary CPU cores and stores its resources in ordinary host RAM.

The model catalogue currently includes NVIDIA GeForce RTX 3090 (Ampere, 24 GiB nominal VRAM) and AMD Radeon RX 6950 XT (RDNA 2, 16 GiB nominal VRAM). Catalogue generation labels are N-2 relative to the published product-family lines recorded in the profile. Core count, boost clock and bandwidth are reference specifications only; they do not affect the execution engine or guarantee comparable throughput.

**Never conflate these values:**

- \`catalog_nominal_vram_bytes\`: manufacturer's model specification.
- \`virtual_vram_capacity_bytes\`: logical allocation ceiling selected by the caller; it cannot exceed the model's nominal memory.
- \`host_memory_budget_bytes\`: actual RAM-backed allocation budget enforced by the software runtime.
- \`physical_vram_bytes\`: always \`0\` in this provider.

\`hardware_accelerated\` is always \`false\`; \`host_memory_backed\` is always \`true\`. No PCI enumeration, vendor driver, MMIO, DMA, firmware access, shader compilation or physical GPU scheduling is performed.

## Executed behavior in v2

- Versioned device profile catalogue and profile metadata.
- Generation-qualified resource handles; stale handles are rejected, and exhausted generations retire their slots rather than being reused.
- Bounded host-RAM-backed buffer and RGBA8 surface allocations.
- Caller-controlled upload/readback while the command queue is idle.
- FIFO command recording and synchronous submission/fence completion.
- \`fill_u32\`, bounded buffer copy, FP32 vector addition and FP32 matrix multiplication.
- RGBA8 surface clear and fixed-point triangle rasterization using the existing tested v1 rasterizer.
- Resource lifetime validation, bounds/overflow checks, alias/alignment checks, queue-depth ceiling, allocation budget and JSON evidence report.

This is a synchronous reference device. A fence is already signalled when \`submit\` returns; there is no asynchronous GPU scheduler or parallel compute engine. The current queue is FIFO and single-threaded.

## Explicitly not implemented

The runtime is not a complete RTX 3090 / RX 6950 XT hardware emulator. It does not currently provide a general shader compiler or shader execution VM, DXIL/SPIR-V ingestion, CUDA/HIP, Vulkan/D3D/Metal device drivers, hardware RT cores, BVH traversal, Tensor Cores, texture samplers/filtering, depth/stencil, blending, multisampling, geometry/tessellation/mesh shaders, swap-chain presentation, video encode/decode, NVENC/AMF, device hotplug, power/clock/voltage control or kernel integration. Model metadata does not simulate any of those units.

No benchmark number is converted into estimated GPU TFLOPS or frame rate. Performance must be measured on the actual CPU host with an explicit workload and reported as CPU-software results.

## Build and verification

The runtime is added to the existing \`pytyliki_softgpu\` static library. The v2 test executable exercises catalogue lookup, CPU-backed compute, FIFO/fence behavior, raster output, allocation limits and honest report fields.

\`\`\`sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release -R 'pytyliki-softgpu-(v1|runtime-v2)' --output-on-failure
\`\`\`

## Catalogue source notes

- NVIDIA GeForce RTX 3090 specifications: https://www.nvidia.com/en-eu/geforce/graphics-cards/30-series/rtx-3090/ (24 GB GDDR6X, 10,496 CUDA cores, Ampere, 1.70 GHz boost).
- AMD Radeon RX 6950 XT specifications: https://www.amd.com/en/products/graphics/desktops/radeon/6000-series/amd-radeon-rx-6950-xt.html (16 GB GDDR6, 5,120 stream processors, up to 2,310 MHz boost, up to 576 GB/s).

These are reference hardware specifications, not performance claims for this software implementation.


Queue recovery: a command execution failure records the failing sequence, discards the remainder of the submitted batch and faults that runtime instance. Create a fresh runtime before submitting more work. The provider is single-threaded and synchronous; it makes no asynchronous GPU scheduling claim.
