#ifndef PYTYLIKI_SOFTGPU_RUNTIME_H
#define PYTYLIKI_SOFTGPU_RUNTIME_H

#include "softgpu.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PL_SG_GPU_RUNTIME_ABI_VERSION 2u
#define PL_SG_GPU_RUNTIME_MAX_RESOURCES 128u
#define PL_SG_GPU_RUNTIME_MAX_COMMANDS 512u
#define PL_SG_GPU_RUNTIME_MAX_RESOURCE_BYTES UINT64_C(1073741824)
#define PL_SG_GPU_RUNTIME_MAX_VIRTUAL_VRAM_BYTES UINT64_C(25769803776)
#define PL_SG_GPU_RUNTIME_MAX_HOST_BUDGET_BYTES UINT64_C(4294967296)

typedef enum {
    PL_SG_GPU_MODEL_NVIDIA_RTX_3090 = 1,
    PL_SG_GPU_MODEL_AMD_RX_6950_XT = 2
} pl_sg_gpu_model_id;

typedef enum {
    PL_SG_GPU_RESOURCE_BUFFER = 1,
    PL_SG_GPU_RESOURCE_SURFACE_RGBA8 = 2
} pl_sg_gpu_resource_kind;

typedef struct {
    uint32_t slot;
    uint32_t generation;
} pl_sg_gpu_handle;

typedef struct {
    uint32_t model_id;
    char model_id_text[48];
    char vendor[16];
    char model_name[64];
    char architecture[32];
    char catalog_current_generation[16];
    char catalog_previous_generation[16];
    char catalog_target_generation[16];
    uint32_t generation_distance;
    uint64_t nominal_vram_bytes;
    uint32_t nominal_shader_units;
    uint32_t nominal_boost_clock_mhz;
    uint32_t nominal_bandwidth_gbs;
} pl_sg_gpu_model_info;

typedef struct {
    uint32_t abi_version;
    uint32_t struct_size;
    uint32_t model_id;
    uint32_t hardware_accelerated;
    uint32_t host_memory_backed;
    uint32_t feature_bits;
    uint32_t max_width;
    uint32_t max_height;
    uint32_t resource_count;
    uint32_t pending_commands;
    uint64_t virtual_vram_capacity_bytes;
    uint64_t host_memory_budget_bytes;
    uint64_t allocated_host_bytes;
    uint64_t completed_commands;
    uint64_t submitted_commands;
    uint64_t failed_sequence;
    uint64_t scalar_operations;
    uint64_t bytes_touched;
} pl_sg_gpu_runtime_info;

typedef struct {
    void *state;
    uint64_t cookie;
} pl_sg_gpu_runtime;

enum {
    PL_SG_GPU_FEATURE_BUFFER_MEMORY = 1u << 0,
    PL_SG_GPU_FEATURE_COMMAND_QUEUE = 1u << 1,
    PL_SG_GPU_FEATURE_SYNCHRONOUS_FENCE = 1u << 2,
    PL_SG_GPU_FEATURE_F32_VECTOR = 1u << 3,
    PL_SG_GPU_FEATURE_F32_MATRIX = 1u << 4,
    PL_SG_GPU_FEATURE_RGBA8_CLEAR = 1u << 5,
    PL_SG_GPU_FEATURE_RGBA8_TRIANGLE = 1u << 6
};

/* Catalogue entries are N-2 architecture profiles, not vendor drivers. */
size_t pl_sg_gpu_model_count(void);
pl_sg_status pl_sg_gpu_model_at(size_t index, pl_sg_gpu_model_info *model);
pl_sg_status pl_sg_gpu_model_get(uint32_t model_id, pl_sg_gpu_model_info *model);

/*
 * The reported VRAM capacity is virtual and may not exceed the selected model's
 * nominal capacity. Resource storage is allocated lazily from ordinary host RAM
 * and is bounded independently by host_memory_budget. Nominal core/clock/bandwidth
 * values are catalogue metadata only; they are not emulated performance.
 * No physical VRAM, MMIO, DMA, firmware, vendor driver, shader compiler, or hardware
 * acceleration is used. A runtime is single-threaded and submit() is synchronous.
 * Initialize the public handle as {0} before the first runtime_init() call.
 */
pl_sg_status pl_sg_gpu_runtime_init(pl_sg_gpu_runtime *runtime,
                                    uint32_t model_id,
                                    uint64_t virtual_vram_capacity_bytes,
                                    uint64_t host_memory_budget_bytes);
pl_sg_status pl_sg_gpu_runtime_destroy(pl_sg_gpu_runtime *runtime);
pl_sg_status pl_sg_gpu_runtime_query(const pl_sg_gpu_runtime *runtime,
                                     pl_sg_gpu_runtime_info *info);
pl_sg_status pl_sg_gpu_write_report(FILE *output,
                                    const pl_sg_gpu_runtime *runtime);

pl_sg_status pl_sg_gpu_buffer_create(pl_sg_gpu_runtime *runtime,
                                     size_t capacity_bytes,
                                     pl_sg_gpu_handle *handle);
pl_sg_status pl_sg_gpu_surface_create_rgba8(pl_sg_gpu_runtime *runtime,
                                            uint32_t width,
                                            uint32_t height,
                                            pl_sg_gpu_handle *handle);
pl_sg_status pl_sg_gpu_resource_destroy(pl_sg_gpu_runtime *runtime,
                                        pl_sg_gpu_handle handle);
pl_sg_status pl_sg_gpu_resource_write(pl_sg_gpu_runtime *runtime,
                                      pl_sg_gpu_handle handle,
                                      size_t offset,
                                      const void *source,
                                      size_t byte_count);
pl_sg_status pl_sg_gpu_resource_read(const pl_sg_gpu_runtime *runtime,
                                     pl_sg_gpu_handle handle,
                                     size_t offset,
                                     void *destination,
                                     size_t byte_count);

pl_sg_status pl_sg_gpu_enqueue_fill_u32(pl_sg_gpu_runtime *runtime,
                                        pl_sg_gpu_handle destination,
                                        size_t offset_bytes,
                                        size_t element_count,
                                        uint32_t value);
pl_sg_status pl_sg_gpu_enqueue_copy(pl_sg_gpu_runtime *runtime,
                                    pl_sg_gpu_handle destination,
                                    size_t destination_offset,
                                    pl_sg_gpu_handle source,
                                    size_t source_offset,
                                    size_t byte_count);
pl_sg_status pl_sg_gpu_enqueue_vector_add_f32(pl_sg_gpu_runtime *runtime,
                                              pl_sg_gpu_handle destination,
                                              size_t destination_offset,
                                              pl_sg_gpu_handle left,
                                              size_t left_offset,
                                              pl_sg_gpu_handle right,
                                              size_t right_offset,
                                              size_t element_count);
pl_sg_status pl_sg_gpu_enqueue_matrix_multiply_f32(
    pl_sg_gpu_runtime *runtime,
    pl_sg_gpu_handle destination, size_t destination_offset,
    pl_sg_gpu_handle left, size_t left_offset,
    pl_sg_gpu_handle right, size_t right_offset,
    size_t rows, size_t inner, size_t columns);
pl_sg_status pl_sg_gpu_enqueue_surface_clear_rgba8(
    pl_sg_gpu_runtime *runtime, pl_sg_gpu_handle surface,
    const uint8_t rgba[4]);
pl_sg_status pl_sg_gpu_enqueue_triangle_rgba8(
    pl_sg_gpu_runtime *runtime, pl_sg_gpu_handle surface,
    int32_t x0_q16, int32_t y0_q16,
    int32_t x1_q16, int32_t y1_q16,
    int32_t x2_q16, int32_t y2_q16,
    const uint8_t rgba[4]);

/* Commands execute in FIFO order; the returned fence is already signalled. */
pl_sg_status pl_sg_gpu_submit(pl_sg_gpu_runtime *runtime,
                              uint64_t *fence_sequence);
pl_sg_status pl_sg_gpu_fence_signalled(const pl_sg_gpu_runtime *runtime,
                                       uint64_t fence_sequence,
                                       int *signalled);

#ifdef __cplusplus
}
#endif
#endif
