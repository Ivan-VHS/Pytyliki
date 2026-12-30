#ifndef PYTYLIKI_SOFTGPU_PIPELINE_H
#define PYTYLIKI_SOFTGPU_PIPELINE_H

#include "softgpu.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float x;
    float y;
    float z;
    float red;
    float green;
    float blue;
    float alpha;
    float u;
    float v;
} pl_sg_vertex_rgba;

typedef struct {
    float *values;
    size_t capacity_elements;
    uint32_t width;
    uint32_t height;
    uint32_t stride_elements;
} pl_sg_depth_surface;

typedef struct {
    const uint8_t *pixels;
    size_t capacity_bytes;
    uint32_t width;
    uint32_t height;
    uint32_t stride_bytes;
    uint32_t filter_mode;
    uint32_t address_mode;
} pl_sg_texture_rgba8;

enum {
    PL_SG_TEXTURE_NEAREST = 0u,
    PL_SG_TEXTURE_LINEAR = 1u
};

enum {
    PL_SG_TEXTURE_CLAMP = 0u,
    PL_SG_TEXTURE_REPEAT = 1u
};

typedef struct {
    uint32_t depth_test;
    uint32_t depth_write;
    uint32_t blend;
    uint32_t cull_backfaces;
    uint32_t scissor_enabled;
    uint32_t scissor_x;
    uint32_t scissor_y;
    uint32_t scissor_width;
    uint32_t scissor_height;
} pl_sg_pipeline_state;

pl_sg_status pl_sg_depth_surface_validate(const pl_sg_depth_surface *depth);
pl_sg_status pl_sg_depth_surface_clear(pl_sg_depth_surface *depth, float value);
pl_sg_status pl_sg_pipeline_draw_triangle_rgba8(
    pl_sg_context *context,
    pl_sg_surface_rgba8 *colour,
    pl_sg_depth_surface *depth,
    const pl_sg_pipeline_state *state,
    const pl_sg_vertex_rgba vertices[3]);

pl_sg_status pl_sg_texture_validate(const pl_sg_texture_rgba8 *texture);
pl_sg_status pl_sg_pipeline_draw_triangle_textured_rgba8(
    pl_sg_context *context,
    pl_sg_surface_rgba8 *colour,
    pl_sg_depth_surface *depth,
    const pl_sg_texture_rgba8 *texture,
    const pl_sg_pipeline_state *state,
    const pl_sg_vertex_rgba vertices[3]);

#ifdef __cplusplus
}
#endif
#endif
