#include "softgpu_runtime.h"

#include <inttypes.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#define PL_SG_GPU_RUNTIME_COOKIE UINT64_C(0x4455434b53475032)
#define PL_SG_GPU_RUNTIME_MAX_DIMENSION 4096u

typedef struct {
    int used;
    int retired;
    uint32_t generation;
    pl_sg_gpu_resource_kind kind;
    uint8_t *bytes;
    size_t capacity_bytes;
    uint32_t width;
    uint32_t height;
    uint32_t stride_bytes;
} pl_sg_gpu_resource;

typedef enum {
    PL_SG_GPU_COMMAND_FILL_U32 = 1,
    PL_SG_GPU_COMMAND_COPY = 2,
    PL_SG_GPU_COMMAND_VECTOR_ADD_F32 = 3,
    PL_SG_GPU_COMMAND_MATRIX_MULTIPLY_F32 = 4,
    PL_SG_GPU_COMMAND_SURFACE_CLEAR_RGBA8 = 5,
    PL_SG_GPU_COMMAND_TRIANGLE_RGBA8 = 6
} pl_sg_gpu_command_kind;

typedef struct {
    pl_sg_gpu_command_kind kind;
    uint64_t sequence;
    pl_sg_gpu_handle destination;
    pl_sg_gpu_handle left;
    pl_sg_gpu_handle right;
    size_t destination_offset;
    size_t left_offset;
    size_t right_offset;
    size_t byte_count;
    size_t element_count;
    size_t rows;
    size_t inner;
    size_t columns;
    uint32_t fill_value;
    uint8_t rgba[4];
    int32_t vertices_q16[6];
} pl_sg_gpu_command;

typedef struct {
    uint64_t cookie;
    uint32_t model_id;
    uint64_t virtual_vram_capacity_bytes;
    uint64_t host_memory_budget_bytes;
    uint64_t allocated_host_bytes;
    uint64_t next_sequence;
    uint64_t submitted_sequence;
    uint64_t completed_sequence;
    uint64_t failed_sequence;
    uint32_t resource_count;
    uint32_t pending_count;
    pl_sg_context accounting;
    pl_sg_gpu_resource resources[PL_SG_GPU_RUNTIME_MAX_RESOURCES];
    pl_sg_gpu_command commands[PL_SG_GPU_RUNTIME_MAX_COMMANDS];
} pl_sg_gpu_runtime_state;

static const pl_sg_gpu_model_info pl_sg_gpu_models[] = {
    {
        PL_SG_GPU_MODEL_NVIDIA_RTX_3090,
        "nvidia-geforce-rtx-3090",
        "NVIDIA",
        "GeForce RTX 3090",
        "Ampere",
        "RTX 50",
        "RTX 40",
        "RTX 30",
        2u,
        UINT64_C(24) * 1024u * 1024u * 1024u,
        10496u,
        1700u,
        936u
    },
    {
        PL_SG_GPU_MODEL_AMD_RX_6950_XT,
        "amd-radeon-rx-6950-xt",
        "AMD",
        "Radeon RX 6950 XT",
        "RDNA 2",
        "RX 9000",
        "RX 7000",
        "RX 6000",
        2u,
        UINT64_C(16) * 1024u * 1024u * 1024u,
        5120u,
        2310u,
        576u
    }
};

static int pl_sg_gpu_size_add(size_t left, size_t right, size_t *result) {
    if (result == NULL || left > SIZE_MAX - right) {
        return 0;
    }
    *result = left + right;
    return 1;
}

static int pl_sg_gpu_size_mul(size_t left, size_t right, size_t *result) {
    if (result == NULL || (right != 0u && left > SIZE_MAX / right)) {
        return 0;
    }
    *result = left * right;
    return 1;
}

static void pl_sg_gpu_account(pl_sg_context *context, uint64_t operations,
                              uint64_t bytes) {
    const uint64_t maximum = (uint64_t)INT64_MAX;
    if (context->completed_commands < maximum) {
        context->completed_commands += 1u;
    }
    if (context->scalar_operations <= maximum &&
        operations <= maximum - context->scalar_operations) {
        context->scalar_operations += operations;
    } else {
        context->scalar_operations = maximum;
    }
    if (context->bytes_touched <= maximum &&
        bytes <= maximum - context->bytes_touched) {
        context->bytes_touched += bytes;
    } else {
        context->bytes_touched = maximum;
    }
}

static pl_sg_gpu_runtime_state *pl_sg_gpu_state(pl_sg_gpu_runtime *runtime) {
    pl_sg_gpu_runtime_state *state;
    if (runtime == NULL || runtime->state == NULL ||
        runtime->cookie != PL_SG_GPU_RUNTIME_COOKIE) {
        return NULL;
    }
    state = (pl_sg_gpu_runtime_state *)runtime->state;
    return state->cookie == PL_SG_GPU_RUNTIME_COOKIE ? state : NULL;
}

static const pl_sg_gpu_runtime_state *pl_sg_gpu_const_state(
    const pl_sg_gpu_runtime *runtime) {
    const pl_sg_gpu_runtime_state *state;
    if (runtime == NULL || runtime->state == NULL ||
        runtime->cookie != PL_SG_GPU_RUNTIME_COOKIE) {
        return NULL;
    }
    state = (const pl_sg_gpu_runtime_state *)runtime->state;
    return state->cookie == PL_SG_GPU_RUNTIME_COOKIE ? state : NULL;
}

static const pl_sg_gpu_model_info *pl_sg_gpu_model_lookup(uint32_t model_id) {
    size_t index;
    for (index = 0u;
         index < sizeof(pl_sg_gpu_models) / sizeof(pl_sg_gpu_models[0]);
         ++index) {
        if (pl_sg_gpu_models[index].model_id == model_id) {
            return &pl_sg_gpu_models[index];
        }
    }
    return NULL;
}

size_t pl_sg_gpu_model_count(void) {
    return sizeof(pl_sg_gpu_models) / sizeof(pl_sg_gpu_models[0]);
}

pl_sg_status pl_sg_gpu_model_at(size_t index, pl_sg_gpu_model_info *model) {
    if (model == NULL || index >= pl_sg_gpu_model_count()) {
        return PL_SG_ERR_ARGUMENT;
    }
    *model = pl_sg_gpu_models[index];
    return PL_SG_OK;
}

pl_sg_status pl_sg_gpu_model_get(uint32_t model_id, pl_sg_gpu_model_info *model) {
    const pl_sg_gpu_model_info *found;
    if (model == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    found = pl_sg_gpu_model_lookup(model_id);
    if (found == NULL) {
        return PL_SG_ERR_NOT_FOUND;
    }
    *model = *found;
    return PL_SG_OK;
}

pl_sg_status pl_sg_gpu_runtime_init(pl_sg_gpu_runtime *runtime,
                                    uint32_t model_id,
                                    uint64_t virtual_vram_capacity_bytes,
                                    uint64_t host_memory_budget_bytes) {
    pl_sg_gpu_runtime_state *state;
    const pl_sg_gpu_model_info *model = pl_sg_gpu_model_lookup(model_id);
    if (runtime == NULL || runtime->state != NULL || runtime->cookie != 0u ||
        model == NULL || virtual_vram_capacity_bytes == 0u ||
        virtual_vram_capacity_bytes > model->nominal_vram_bytes ||
        virtual_vram_capacity_bytes > PL_SG_GPU_RUNTIME_MAX_VIRTUAL_VRAM_BYTES ||
        host_memory_budget_bytes == 0u ||
        host_memory_budget_bytes > PL_SG_GPU_RUNTIME_MAX_HOST_BUDGET_BYTES ||
        host_memory_budget_bytes > (uint64_t)SIZE_MAX) {
        return PL_SG_ERR_ARGUMENT;
    }
    runtime->state = NULL;
    runtime->cookie = 0u;
    state = (pl_sg_gpu_runtime_state *)calloc(1u, sizeof(*state));
    if (state == NULL) {
        return PL_SG_ERR_BUDGET;
    }
    if (pl_sg_init(&state->accounting, host_memory_budget_bytes) != PL_SG_OK) {
        free(state);
        return PL_SG_ERR_ARGUMENT;
    }
    state->cookie = PL_SG_GPU_RUNTIME_COOKIE;
    state->model_id = model_id;
    state->virtual_vram_capacity_bytes = virtual_vram_capacity_bytes;
    state->host_memory_budget_bytes = host_memory_budget_bytes;
    runtime->state = state;
    runtime->cookie = PL_SG_GPU_RUNTIME_COOKIE;
    return PL_SG_OK;
}

pl_sg_status pl_sg_gpu_runtime_destroy(pl_sg_gpu_runtime *runtime) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    size_t index;
    if (state == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    for (index = 0u; index < PL_SG_GPU_RUNTIME_MAX_RESOURCES; ++index) {
        free(state->resources[index].bytes);
        state->resources[index].bytes = NULL;
    }
    state->cookie = 0u;
    free(state);
    runtime->state = NULL;
    runtime->cookie = 0u;
    return PL_SG_OK;
}

pl_sg_status pl_sg_gpu_runtime_query(const pl_sg_gpu_runtime *runtime,
                                     pl_sg_gpu_runtime_info *info) {
    const pl_sg_gpu_runtime_state *state = pl_sg_gpu_const_state(runtime);
    if (state == NULL || info == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    (void)memset(info, 0, sizeof(*info));
    info->abi_version = PL_SG_GPU_RUNTIME_ABI_VERSION;
    info->struct_size = (uint32_t)sizeof(*info);
    info->model_id = state->model_id;
    info->hardware_accelerated = 0u;
    info->host_memory_backed = 1u;
    info->feature_bits = PL_SG_GPU_FEATURE_BUFFER_MEMORY |
                         PL_SG_GPU_FEATURE_COMMAND_QUEUE |
                         PL_SG_GPU_FEATURE_SYNCHRONOUS_FENCE |
                         PL_SG_GPU_FEATURE_F32_VECTOR |
                         PL_SG_GPU_FEATURE_F32_MATRIX |
                         PL_SG_GPU_FEATURE_RGBA8_CLEAR |
                         PL_SG_GPU_FEATURE_RGBA8_TRIANGLE;
    info->max_width = PL_SG_GPU_RUNTIME_MAX_DIMENSION;
    info->max_height = PL_SG_GPU_RUNTIME_MAX_DIMENSION;
    info->resource_count = state->resource_count;
    info->pending_commands = state->pending_count;
    info->virtual_vram_capacity_bytes = state->virtual_vram_capacity_bytes;
    info->host_memory_budget_bytes = state->host_memory_budget_bytes;
    info->allocated_host_bytes = state->allocated_host_bytes;
    info->completed_commands = state->completed_sequence;
    info->submitted_commands = state->submitted_sequence;
    info->failed_sequence = state->failed_sequence;
    info->scalar_operations = state->accounting.scalar_operations;
    info->bytes_touched = state->accounting.bytes_touched;
    return PL_SG_OK;
}

pl_sg_status pl_sg_gpu_write_report(FILE *output,
                                    const pl_sg_gpu_runtime *runtime) {
    const pl_sg_gpu_runtime_state *state = pl_sg_gpu_const_state(runtime);
    const pl_sg_gpu_model_info *model;
    pl_sg_gpu_runtime_info info;
    if (output == NULL || state == NULL ||
        pl_sg_gpu_runtime_query(runtime, &info) != PL_SG_OK) {
        return PL_SG_ERR_ARGUMENT;
    }
    model = pl_sg_gpu_model_lookup(state->model_id);
    if (model == NULL) {
        return PL_SG_ERR_STATE;
    }
    if (fprintf(output,
        "{\n"
        "  \"schema\": \"pytyliki.softgpu-device-report.v2\",\n"
        "  \"provider\": \"pytyliki-softgpu\",\n"
        "  \"profile_id\": \"%s\",\n"
        "  \"vendor\": \"%s\",\n"
        "  \"model_name\": \"%s\",\n"
        "  \"architecture\": \"%s\",\n"
        "  \"catalog_current_generation\": \"%s\",\n"
        "  \"catalog_previous_generation\": \"%s\",\n"
        "  \"catalog_target_generation\": \"%s\",\n"
        "  \"generation_distance\": %u,\n"
        "  \"catalog_nominal_vram_bytes\": %" PRIu64 ",\n"
        "  \"catalog_nominal_shader_units\": %u,\n"
        "  \"catalog_nominal_boost_clock_mhz\": %u,\n"
        "  \"catalog_nominal_bandwidth_gbs\": %u,\n"
        "  \"backend\": \"cpu-scalar\",\n"
        "  \"api_version\": %u,\n"
        "  \"virtual_vram_capacity_bytes\": %" PRIu64 ",\n"
        "  \"host_memory_budget_bytes\": %" PRIu64 ",\n"
        "  \"allocated_host_bytes\": %" PRIu64 ",\n"
        "  \"physical_vram_bytes\": 0,\n"
        "  \"hardware_accelerated\": false,\n"
        "  \"host_memory_backed\": true,\n"
        "  \"controls_performed\": false,\n"
        "  \"feature_bits\": %u,\n"
        "  \"completed_commands\": %" PRIu64 ",\n"
        "  \"submitted_commands\": %" PRIu64 ",\n"
        "  \"failed_sequence\": %" PRIu64 ",\n"
        "  \"scalar_operations\": %" PRIu64 ",\n"
        "  \"bytes_touched\": %" PRIu64 "\n"
        "}\n",
        model->model_id_text, model->vendor, model->model_name,
        model->architecture, model->catalog_current_generation,
        model->catalog_previous_generation, model->catalog_target_generation,
        model->generation_distance, model->nominal_vram_bytes,
        model->nominal_shader_units, model->nominal_boost_clock_mhz,
        model->nominal_bandwidth_gbs, PL_SG_GPU_RUNTIME_ABI_VERSION,
        info.virtual_vram_capacity_bytes, info.host_memory_budget_bytes,
        info.allocated_host_bytes, info.feature_bits,
        info.completed_commands, info.submitted_commands, info.failed_sequence,
        info.scalar_operations, info.bytes_touched) < 0) {
        return PL_SG_ERR_IO;
    }
    return PL_SG_OK;
}

static pl_sg_gpu_resource *pl_sg_gpu_resource_lookup(
    pl_sg_gpu_runtime_state *state, pl_sg_gpu_handle handle) {
    pl_sg_gpu_resource *resource;
    if (state == NULL || handle.slot >= PL_SG_GPU_RUNTIME_MAX_RESOURCES ||
        handle.generation == 0u) {
        return NULL;
    }
    resource = &state->resources[handle.slot];
    if (!resource->used || resource->generation != handle.generation) {
        return NULL;
    }
    return resource;
}

static const pl_sg_gpu_resource *pl_sg_gpu_resource_lookup_const(
    const pl_sg_gpu_runtime_state *state, pl_sg_gpu_handle handle) {
    const pl_sg_gpu_resource *resource;
    if (state == NULL || handle.slot >= PL_SG_GPU_RUNTIME_MAX_RESOURCES ||
        handle.generation == 0u) {
        return NULL;
    }
    resource = &state->resources[handle.slot];
    if (!resource->used || resource->generation != handle.generation) {
        return NULL;
    }
    return resource;
}

static pl_sg_status pl_sg_gpu_resource_create(
    pl_sg_gpu_runtime_state *state, pl_sg_gpu_resource_kind kind,
    size_t bytes, uint32_t width, uint32_t height,
    pl_sg_gpu_handle *handle) {
    size_t index;
    size_t next_used_size;
    pl_sg_gpu_resource *resource = NULL;
    if (state == NULL || handle == NULL || bytes == 0u ||
        bytes > (size_t)PL_SG_GPU_RUNTIME_MAX_RESOURCE_BYTES) {
        return PL_SG_ERR_ARGUMENT;
    }
    if (state->allocated_host_bytes > state->virtual_vram_capacity_bytes ||
        state->allocated_host_bytes > state->host_memory_budget_bytes ||
        (uint64_t)bytes > state->virtual_vram_capacity_bytes -
            state->allocated_host_bytes ||
        (uint64_t)bytes > state->host_memory_budget_bytes -
            state->allocated_host_bytes) {
        return PL_SG_ERR_BUDGET;
    }
    if (!pl_sg_gpu_size_add((size_t)state->allocated_host_bytes, bytes,
                            &next_used_size)) {
        return PL_SG_ERR_OVERFLOW;
    }
    for (index = 0u; index < PL_SG_GPU_RUNTIME_MAX_RESOURCES; ++index) {
        if (!state->resources[index].used && !state->resources[index].retired) {
            resource = &state->resources[index];
            handle->slot = (uint32_t)index;
            break;
        }
    }
    if (resource == NULL) {
        return PL_SG_ERR_CAPACITY;
    }
    resource->bytes = (uint8_t *)calloc(1u, bytes);
    if (resource->bytes == NULL) {
        return PL_SG_ERR_BUDGET;
    }
    if (resource->generation == UINT32_MAX) {
        free(resource->bytes);
        resource->bytes = NULL;
        resource->retired = 1;
        return PL_SG_ERR_CAPACITY;
    }
    resource->generation += 1u;
    resource->used = 1;
    resource->kind = kind;
    resource->capacity_bytes = bytes;
    resource->width = width;
    resource->height = height;
    resource->stride_bytes = kind == PL_SG_GPU_RESOURCE_SURFACE_RGBA8
        ? width * 4u : 0u;
    state->allocated_host_bytes = (uint64_t)next_used_size;
    state->resource_count += 1u;
    handle->generation = resource->generation;
    return PL_SG_OK;
}

pl_sg_status pl_sg_gpu_buffer_create(pl_sg_gpu_runtime *runtime,
                                     size_t capacity_bytes,
                                     pl_sg_gpu_handle *handle) {
    return pl_sg_gpu_resource_create(pl_sg_gpu_state(runtime),
        PL_SG_GPU_RESOURCE_BUFFER, capacity_bytes, 0u, 0u, handle);
}

pl_sg_status pl_sg_gpu_surface_create_rgba8(pl_sg_gpu_runtime *runtime,
                                            uint32_t width,
                                            uint32_t height,
                                            pl_sg_gpu_handle *handle) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    size_t pixels;
    size_t bytes;
    if (state == NULL || width == 0u || height == 0u ||
        width > PL_SG_GPU_RUNTIME_MAX_DIMENSION ||
        height > PL_SG_GPU_RUNTIME_MAX_DIMENSION ||
        !pl_sg_gpu_size_mul((size_t)width, (size_t)height, &pixels) ||
        !pl_sg_gpu_size_mul(pixels, 4u, &bytes)) {
        return PL_SG_ERR_ARGUMENT;
    }
    return pl_sg_gpu_resource_create(state, PL_SG_GPU_RESOURCE_SURFACE_RGBA8,
                                     bytes, width, height, handle);
}

static int pl_sg_gpu_command_uses_handle(const pl_sg_gpu_command *command,
                                         pl_sg_gpu_handle handle) {
    if (command->destination.slot == handle.slot &&
        command->destination.generation == handle.generation) {
        return 1;
    }
    if ((command->kind == PL_SG_GPU_COMMAND_COPY ||
         command->kind == PL_SG_GPU_COMMAND_VECTOR_ADD_F32 ||
         command->kind == PL_SG_GPU_COMMAND_MATRIX_MULTIPLY_F32) &&
        ((command->left.slot == handle.slot &&
          command->left.generation == handle.generation) ||
         (command->right.slot == handle.slot &&
          command->right.generation == handle.generation))) {
        return 1;
    }
    return 0;
}

pl_sg_status pl_sg_gpu_resource_destroy(pl_sg_gpu_runtime *runtime,
                                        pl_sg_gpu_handle handle) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    pl_sg_gpu_resource *resource;
    size_t index;
    size_t allocation_bytes;
    if (state == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    resource = pl_sg_gpu_resource_lookup(state, handle);
    if (resource == NULL) {
        return PL_SG_ERR_STALE;
    }
    for (index = 0u; index < state->pending_count; ++index) {
        if (pl_sg_gpu_command_uses_handle(&state->commands[index], handle)) {
            return PL_SG_ERR_STATE;
        }
    }
    allocation_bytes = resource->capacity_bytes;
    free(resource->bytes);
    resource->bytes = NULL;
    resource->capacity_bytes = 0u;
    resource->width = 0u;
    resource->height = 0u;
    resource->stride_bytes = 0u;
    resource->used = 0;
    resource->retired = resource->generation == UINT32_MAX;
    resource->kind = 0;
    state->allocated_host_bytes -= (uint64_t)allocation_bytes;
    state->resource_count -= 1u;
    return PL_SG_OK;
}

static pl_sg_status pl_sg_gpu_resource_transfer(
    const pl_sg_gpu_runtime_state *state, pl_sg_gpu_handle handle,
    size_t offset, void *buffer, size_t byte_count, int write_to_resource) {
    const pl_sg_gpu_resource *resource;
    size_t end;
    if (state == NULL || buffer == NULL || byte_count == 0u) {
        return PL_SG_ERR_ARGUMENT;
    }
    resource = pl_sg_gpu_resource_lookup_const(state, handle);
    if (resource == NULL) {
        return PL_SG_ERR_STALE;
    }
    if (state->pending_count != 0u) {
        return PL_SG_ERR_STATE;
    }
    if (!pl_sg_gpu_size_add(offset, byte_count, &end) ||
        end > resource->capacity_bytes) {
        return PL_SG_ERR_CAPACITY;
    }
    if (write_to_resource) {
        (void)memcpy(resource->bytes + offset, buffer, byte_count);
    } else {
        (void)memcpy(buffer, resource->bytes + offset, byte_count);
    }
    return PL_SG_OK;
}

pl_sg_status pl_sg_gpu_resource_write(pl_sg_gpu_runtime *runtime,
                                      pl_sg_gpu_handle handle,
                                      size_t offset,
                                      const void *source,
                                      size_t byte_count) {
    return pl_sg_gpu_resource_transfer(pl_sg_gpu_const_state(runtime), handle,
        offset, (void *)source, byte_count, 1);
}

pl_sg_status pl_sg_gpu_resource_read(const pl_sg_gpu_runtime *runtime,
                                     pl_sg_gpu_handle handle,
                                     size_t offset,
                                     void *destination,
                                     size_t byte_count) {
    return pl_sg_gpu_resource_transfer(pl_sg_gpu_const_state(runtime), handle,
        offset, destination, byte_count, 0);
}

static int pl_sg_gpu_ranges_overlap(size_t a_offset, size_t a_bytes,
                                    size_t b_offset, size_t b_bytes) {
    size_t a_end;
    size_t b_end;
    if (!pl_sg_gpu_size_add(a_offset, a_bytes, &a_end) ||
        !pl_sg_gpu_size_add(b_offset, b_bytes, &b_end)) {
        return 1;
    }
    return a_offset < b_end && b_offset < a_end;
}

static pl_sg_status pl_sg_gpu_enqueue(pl_sg_gpu_runtime_state *state,
                                     pl_sg_gpu_command *command) {
    if (state == NULL || command == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    /* A failed synchronous batch faults this runtime; recreate it to resume. */
    if (state->failed_sequence != 0u) {
        return PL_SG_ERR_STATE;
    }
    if (state->pending_count >= PL_SG_GPU_RUNTIME_MAX_COMMANDS) {
        return PL_SG_ERR_QUEUE;
    }
    if (state->next_sequence == UINT64_MAX) {
        return PL_SG_ERR_CAPACITY;
    }
    state->next_sequence += 1u;
    command->sequence = state->next_sequence;
    state->commands[state->pending_count] = *command;
    state->pending_count += 1u;
    return PL_SG_OK;
}

pl_sg_status pl_sg_gpu_enqueue_fill_u32(pl_sg_gpu_runtime *runtime,
                                        pl_sg_gpu_handle destination,
                                        size_t offset_bytes,
                                        size_t element_count,
                                        uint32_t value) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    pl_sg_gpu_resource *resource;
    pl_sg_gpu_command command;
    size_t bytes;
    size_t end;
    if (state == NULL || element_count == 0u ||
        !pl_sg_gpu_size_mul(element_count, sizeof(uint32_t), &bytes)) {
        return PL_SG_ERR_ARGUMENT;
    }
    resource = pl_sg_gpu_resource_lookup(state, destination);
    if (resource == NULL) {
        return PL_SG_ERR_STALE;
    }
    if (resource->kind != PL_SG_GPU_RESOURCE_BUFFER ||
        !pl_sg_gpu_size_add(offset_bytes, bytes, &end) ||
        end > resource->capacity_bytes) {
        return PL_SG_ERR_CAPACITY;
    }
    (void)memset(&command, 0, sizeof(command));
    command.kind = PL_SG_GPU_COMMAND_FILL_U32;
    command.destination = destination;
    command.destination_offset = offset_bytes;
    command.element_count = element_count;
    command.fill_value = value;
    return pl_sg_gpu_enqueue(state, &command);
}

pl_sg_status pl_sg_gpu_enqueue_copy(pl_sg_gpu_runtime *runtime,
                                    pl_sg_gpu_handle destination,
                                    size_t destination_offset,
                                    pl_sg_gpu_handle source,
                                    size_t source_offset,
                                    size_t byte_count) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    pl_sg_gpu_resource *dst;
    pl_sg_gpu_resource *src;
    pl_sg_gpu_command command;
    size_t dst_end;
    size_t src_end;
    if (state == NULL || byte_count == 0u) {
        return PL_SG_ERR_ARGUMENT;
    }
    dst = pl_sg_gpu_resource_lookup(state, destination);
    src = pl_sg_gpu_resource_lookup(state, source);
    if (dst == NULL || src == NULL) {
        return PL_SG_ERR_STALE;
    }
    if (dst->kind != PL_SG_GPU_RESOURCE_BUFFER ||
        src->kind != PL_SG_GPU_RESOURCE_BUFFER ||
        !pl_sg_gpu_size_add(destination_offset, byte_count, &dst_end) ||
        !pl_sg_gpu_size_add(source_offset, byte_count, &src_end) ||
        dst_end > dst->capacity_bytes || src_end > src->capacity_bytes) {
        return PL_SG_ERR_CAPACITY;
    }
    (void)memset(&command, 0, sizeof(command));
    command.kind = PL_SG_GPU_COMMAND_COPY;
    command.destination = destination;
    command.left = source;
    command.destination_offset = destination_offset;
    command.left_offset = source_offset;
    command.byte_count = byte_count;
    return pl_sg_gpu_enqueue(state, &command);
}

pl_sg_status pl_sg_gpu_enqueue_vector_add_f32(pl_sg_gpu_runtime *runtime,
                                              pl_sg_gpu_handle destination,
                                              size_t destination_offset,
                                              pl_sg_gpu_handle left,
                                              size_t left_offset,
                                              pl_sg_gpu_handle right,
                                              size_t right_offset,
                                              size_t element_count) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    pl_sg_gpu_resource *dst;
    pl_sg_gpu_resource *lhs;
    pl_sg_gpu_resource *rhs;
    pl_sg_gpu_command command;
    size_t bytes;
    size_t dst_end, lhs_end, rhs_end;
    if (state == NULL || element_count == 0u ||
        element_count > (size_t)PL_SG_MAX_ELEMENTS ||
        !pl_sg_gpu_size_mul(element_count, sizeof(float), &bytes)) {
        return PL_SG_ERR_ARGUMENT;
    }
    dst = pl_sg_gpu_resource_lookup(state, destination);
    lhs = pl_sg_gpu_resource_lookup(state, left);
    rhs = pl_sg_gpu_resource_lookup(state, right);
    if (dst == NULL || lhs == NULL || rhs == NULL) {
        return PL_SG_ERR_STALE;
    }
    if (destination_offset % _Alignof(float) != 0u ||
        left_offset % _Alignof(float) != 0u ||
        right_offset % _Alignof(float) != 0u) {
        return PL_SG_ERR_ARGUMENT;
    }
    if (dst->kind != PL_SG_GPU_RESOURCE_BUFFER ||
        lhs->kind != PL_SG_GPU_RESOURCE_BUFFER ||
        rhs->kind != PL_SG_GPU_RESOURCE_BUFFER ||
        !pl_sg_gpu_size_add(destination_offset, bytes, &dst_end) ||
        !pl_sg_gpu_size_add(left_offset, bytes, &lhs_end) ||
        !pl_sg_gpu_size_add(right_offset, bytes, &rhs_end) ||
        dst_end > dst->capacity_bytes || lhs_end > lhs->capacity_bytes ||
        rhs_end > rhs->capacity_bytes) {
        return PL_SG_ERR_CAPACITY;
    }
    if ((destination.slot == left.slot && destination.generation == left.generation &&
         pl_sg_gpu_ranges_overlap(destination_offset, bytes, left_offset, bytes)) ||
        (destination.slot == right.slot && destination.generation == right.generation &&
         pl_sg_gpu_ranges_overlap(destination_offset, bytes, right_offset, bytes))) {
        return PL_SG_ERR_ARGUMENT;
    }
    (void)memset(&command, 0, sizeof(command));
    command.kind = PL_SG_GPU_COMMAND_VECTOR_ADD_F32;
    command.destination = destination;
    command.left = left;
    command.right = right;
    command.destination_offset = destination_offset;
    command.left_offset = left_offset;
    command.right_offset = right_offset;
    command.element_count = element_count;
    return pl_sg_gpu_enqueue(state, &command);
}

pl_sg_status pl_sg_gpu_enqueue_matrix_multiply_f32(
    pl_sg_gpu_runtime *runtime,
    pl_sg_gpu_handle destination, size_t destination_offset,
    pl_sg_gpu_handle left, size_t left_offset,
    pl_sg_gpu_handle right, size_t right_offset,
    size_t rows, size_t inner, size_t columns) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    pl_sg_gpu_resource *dst;
    pl_sg_gpu_resource *lhs;
    pl_sg_gpu_resource *rhs;
    pl_sg_gpu_command command;
    size_t left_count, right_count, output_count;
    size_t left_bytes, right_bytes, output_bytes;
    size_t dst_end, lhs_end, rhs_end;
    if (state == NULL || rows == 0u || inner == 0u || columns == 0u ||
        rows > (size_t)PL_SG_MAX_DIMENSION ||
        inner > (size_t)PL_SG_MAX_DIMENSION ||
        columns > (size_t)PL_SG_MAX_DIMENSION ||
        !pl_sg_gpu_size_mul(rows, inner, &left_count) ||
        !pl_sg_gpu_size_mul(inner, columns, &right_count) ||
        !pl_sg_gpu_size_mul(rows, columns, &output_count) ||
        left_count > (size_t)PL_SG_MAX_ELEMENTS ||
        right_count > (size_t)PL_SG_MAX_ELEMENTS ||
        output_count > (size_t)PL_SG_MAX_ELEMENTS ||
        !pl_sg_gpu_size_mul(left_count, sizeof(float), &left_bytes) ||
        !pl_sg_gpu_size_mul(right_count, sizeof(float), &right_bytes) ||
        !pl_sg_gpu_size_mul(output_count, sizeof(float), &output_bytes)) {
        return PL_SG_ERR_CAPACITY;
    }
    dst = pl_sg_gpu_resource_lookup(state, destination);
    lhs = pl_sg_gpu_resource_lookup(state, left);
    rhs = pl_sg_gpu_resource_lookup(state, right);
    if (dst == NULL || lhs == NULL || rhs == NULL) {
        return PL_SG_ERR_STALE;
    }
    if (destination_offset % _Alignof(float) != 0u ||
        left_offset % _Alignof(float) != 0u ||
        right_offset % _Alignof(float) != 0u) {
        return PL_SG_ERR_ARGUMENT;
    }
    if (dst->kind != PL_SG_GPU_RESOURCE_BUFFER ||
        lhs->kind != PL_SG_GPU_RESOURCE_BUFFER ||
        rhs->kind != PL_SG_GPU_RESOURCE_BUFFER ||
        !pl_sg_gpu_size_add(destination_offset, output_bytes, &dst_end) ||
        !pl_sg_gpu_size_add(left_offset, left_bytes, &lhs_end) ||
        !pl_sg_gpu_size_add(right_offset, right_bytes, &rhs_end) ||
        dst_end > dst->capacity_bytes || lhs_end > lhs->capacity_bytes ||
        rhs_end > rhs->capacity_bytes) {
        return PL_SG_ERR_CAPACITY;
    }
    if ((destination.slot == left.slot && destination.generation == left.generation &&
         pl_sg_gpu_ranges_overlap(destination_offset, output_bytes, left_offset, left_bytes)) ||
        (destination.slot == right.slot && destination.generation == right.generation &&
         pl_sg_gpu_ranges_overlap(destination_offset, output_bytes, right_offset, right_bytes))) {
        return PL_SG_ERR_ARGUMENT;
    }
    (void)memset(&command, 0, sizeof(command));
    command.kind = PL_SG_GPU_COMMAND_MATRIX_MULTIPLY_F32;
    command.destination = destination;
    command.left = left;
    command.right = right;
    command.destination_offset = destination_offset;
    command.left_offset = left_offset;
    command.right_offset = right_offset;
    command.rows = rows;
    command.inner = inner;
    command.columns = columns;
    return pl_sg_gpu_enqueue(state, &command);
}

pl_sg_status pl_sg_gpu_enqueue_surface_clear_rgba8(
    pl_sg_gpu_runtime *runtime, pl_sg_gpu_handle surface,
    const uint8_t rgba[4]) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    pl_sg_gpu_resource *resource;
    pl_sg_gpu_command command;
    if (state == NULL || rgba == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    resource = pl_sg_gpu_resource_lookup(state, surface);
    if (resource == NULL) {
        return PL_SG_ERR_STALE;
    }
    if (resource->kind != PL_SG_GPU_RESOURCE_SURFACE_RGBA8) {
        return PL_SG_ERR_ARGUMENT;
    }
    (void)memset(&command, 0, sizeof(command));
    command.kind = PL_SG_GPU_COMMAND_SURFACE_CLEAR_RGBA8;
    command.destination = surface;
    (void)memcpy(command.rgba, rgba, sizeof(command.rgba));
    return pl_sg_gpu_enqueue(state, &command);
}

pl_sg_status pl_sg_gpu_enqueue_triangle_rgba8(
    pl_sg_gpu_runtime *runtime, pl_sg_gpu_handle surface,
    int32_t x0_q16, int32_t y0_q16,
    int32_t x1_q16, int32_t y1_q16,
    int32_t x2_q16, int32_t y2_q16,
    const uint8_t rgba[4]) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    pl_sg_gpu_resource *resource;
    pl_sg_gpu_command command;
    if (state == NULL || rgba == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    resource = pl_sg_gpu_resource_lookup(state, surface);
    if (resource == NULL) {
        return PL_SG_ERR_STALE;
    }
    if (resource->kind != PL_SG_GPU_RESOURCE_SURFACE_RGBA8) {
        return PL_SG_ERR_ARGUMENT;
    }
    (void)memset(&command, 0, sizeof(command));
    command.kind = PL_SG_GPU_COMMAND_TRIANGLE_RGBA8;
    command.destination = surface;
    command.vertices_q16[0] = x0_q16;
    command.vertices_q16[1] = y0_q16;
    command.vertices_q16[2] = x1_q16;
    command.vertices_q16[3] = y1_q16;
    command.vertices_q16[4] = x2_q16;
    command.vertices_q16[5] = y2_q16;
    (void)memcpy(command.rgba, rgba, sizeof(command.rgba));
    return pl_sg_gpu_enqueue(state, &command);
}

static pl_sg_status pl_sg_gpu_execute_command(
    pl_sg_gpu_runtime_state *state, const pl_sg_gpu_command *command) {
    pl_sg_gpu_resource *dst;
    pl_sg_gpu_resource *lhs;
    pl_sg_gpu_resource *rhs;
    switch (command->kind) {
        case PL_SG_GPU_COMMAND_FILL_U32: {
            size_t index;
            uint8_t *destination;
            dst = pl_sg_gpu_resource_lookup(state, command->destination);
            if (dst == NULL || dst->kind != PL_SG_GPU_RESOURCE_BUFFER) {
                return PL_SG_ERR_STALE;
            }
            destination = dst->bytes + command->destination_offset;
            for (index = 0u; index < command->element_count; ++index) {
                (void)memcpy(destination + index * sizeof(uint32_t),
                             &command->fill_value, sizeof(command->fill_value));
            }
            pl_sg_gpu_account(&state->accounting, command->element_count,
                (uint64_t)command->element_count * sizeof(uint32_t));
            return PL_SG_OK;
        }
        case PL_SG_GPU_COMMAND_COPY:
            dst = pl_sg_gpu_resource_lookup(state, command->destination);
            lhs = pl_sg_gpu_resource_lookup(state, command->left);
            if (dst == NULL || lhs == NULL) {
                return PL_SG_ERR_STALE;
            }
            (void)memmove(dst->bytes + command->destination_offset,
                          lhs->bytes + command->left_offset,
                          command->byte_count);
            pl_sg_gpu_account(&state->accounting, command->byte_count,
                          (uint64_t)command->byte_count * 2u);
            return PL_SG_OK;
        case PL_SG_GPU_COMMAND_VECTOR_ADD_F32:
            dst = pl_sg_gpu_resource_lookup(state, command->destination);
            lhs = pl_sg_gpu_resource_lookup(state, command->left);
            rhs = pl_sg_gpu_resource_lookup(state, command->right);
            if (dst == NULL || lhs == NULL || rhs == NULL) {
                return PL_SG_ERR_STALE;
            }
            return pl_sg_vector_add_f32(&state->accounting,
                (float *)(void *)(dst->bytes + command->destination_offset),
                (const float *)(const void *)(lhs->bytes + command->left_offset),
                (const float *)(const void *)(rhs->bytes + command->right_offset),
                command->element_count);
        case PL_SG_GPU_COMMAND_MATRIX_MULTIPLY_F32:
            dst = pl_sg_gpu_resource_lookup(state, command->destination);
            lhs = pl_sg_gpu_resource_lookup(state, command->left);
            rhs = pl_sg_gpu_resource_lookup(state, command->right);
            if (dst == NULL || lhs == NULL || rhs == NULL) {
                return PL_SG_ERR_STALE;
            }
            return pl_sg_matrix_multiply_f32(&state->accounting,
                (float *)(void *)(dst->bytes + command->destination_offset),
                (const float *)(const void *)(lhs->bytes + command->left_offset),
                (const float *)(const void *)(rhs->bytes + command->right_offset),
                command->rows, command->inner, command->columns);
        case PL_SG_GPU_COMMAND_SURFACE_CLEAR_RGBA8:
        case PL_SG_GPU_COMMAND_TRIANGLE_RGBA8: {
            pl_sg_surface_rgba8 surface;
            dst = pl_sg_gpu_resource_lookup(state, command->destination);
            if (dst == NULL || dst->kind != PL_SG_GPU_RESOURCE_SURFACE_RGBA8) {
                return PL_SG_ERR_STALE;
            }
            surface.pixels = dst->bytes;
            surface.capacity_bytes = dst->capacity_bytes;
            surface.width = dst->width;
            surface.height = dst->height;
            surface.stride_bytes = dst->stride_bytes;
            if (command->kind == PL_SG_GPU_COMMAND_SURFACE_CLEAR_RGBA8) {
                return pl_sg_surface_clear_rgba8(&state->accounting,
                                                  &surface, command->rgba);
            }
            return pl_sg_draw_triangle_rgba8(&state->accounting, &surface,
                command->vertices_q16[0], command->vertices_q16[1],
                command->vertices_q16[2], command->vertices_q16[3],
                command->vertices_q16[4], command->vertices_q16[5],
                command->rgba);
        }
        default:
            return PL_SG_ERR_ARGUMENT;
    }
}

pl_sg_status pl_sg_gpu_submit(pl_sg_gpu_runtime *runtime,
                              uint64_t *fence_sequence) {
    pl_sg_gpu_runtime_state *state = pl_sg_gpu_state(runtime);
    size_t index;
    uint64_t completed = 0u;
    if (state == NULL || fence_sequence == NULL) {
        return PL_SG_ERR_ARGUMENT;
    }
    if (state->pending_count == 0u) {
        *fence_sequence = state->completed_sequence;
        return PL_SG_OK;
    }
    state->submitted_sequence =
        state->commands[state->pending_count - 1u].sequence;
    for (index = 0u; index < state->pending_count; ++index) {
        const pl_sg_gpu_command *command = &state->commands[index];
        pl_sg_status status = pl_sg_gpu_execute_command(state, command);
        if (status != PL_SG_OK) {
            state->failed_sequence = command->sequence;
            state->pending_count = 0u;
            *fence_sequence = state->completed_sequence;
            return status;
        }
        completed = command->sequence;
        state->completed_sequence = completed;
    }
    state->pending_count = 0u;
    *fence_sequence = completed;
    return PL_SG_OK;
}

pl_sg_status pl_sg_gpu_fence_signalled(const pl_sg_gpu_runtime *runtime,
                                       uint64_t fence_sequence,
                                       int *signalled) {
    const pl_sg_gpu_runtime_state *state = pl_sg_gpu_const_state(runtime);
    if (state == NULL || signalled == NULL || fence_sequence == 0u ||
        fence_sequence > state->submitted_sequence) {
        return PL_SG_ERR_ARGUMENT;
    }
    *signalled = state->completed_sequence >= fence_sequence;
    return PL_SG_OK;
}
