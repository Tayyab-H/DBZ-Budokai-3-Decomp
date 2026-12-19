#include "m2c_prelude.h"
#include "scene_runtime_quad_draw.h"

typedef struct {
    u8 prefix[0x14];
    u32 selection_table;
} SceneQuadResource;
typedef struct {
    u8 prefix[0x10];
    s16 width, height;
} SceneQuadEntry;

u32 update_gs_display_mode(u32);
void flush_render_packet_batch(void);
void FUN_00136e80(u32, const void *, s32, s32, u64);
typedef union { u128 alignment; f32 values[4]; } SceneFloatVector;
/* The native projector loads an aligned vector and uses only its x/y/z lanes. */
typedef union {
    u128 alignment;
    struct { f32 x, y, z; } xyz;
} ProjectedPoint;

void set_resource_translation_context(const void *, u32);
void emit_transformed_render_vertex(const void *, const f32 *, const void *);

void emit_scene_runtime_resource_quad(const void *resource, s32 selection,
                                     u32 translation, const f32 *position)
{
    SceneFloatVector color;
    ProjectedPoint upper, lower, upper_uv, lower_uv;
    u32 display;
    const SceneQuadResource *header;
    const u8 *base;
    const u32 *offsets;
    const SceneQuadEntry *entry;
    f32 one = 1.0f;
    f32 half = 0.5f;
    u64 descriptor;
    display = update_gs_display_mode(0);
    base = resource;
    header = resource;
    /* Stock resource 0x10803 supplies selections 1 through 4. */
    offsets = (const u32 *)(base + header->selection_table);
    entry = (const SceneQuadEntry *)(base + offsets[selection]);

    color.values[0] = one;
    color.values[1] = one;
    color.values[2] = one;
    color.values[3] = one;
    upper.xyz.x = position[0] - half * (f32)entry->width - half;
    upper.xyz.y = position[1] - half * (f32)entry->height - half;
    upper.xyz.z = position[2];
    upper_uv.xyz.x = 0.0f;
    upper_uv.xyz.y = 0.0f;
    upper_uv.xyz.z = one;
    lower.xyz.x = half + (upper.xyz.x + (f32)entry->width);
    lower.xyz.y = half + (upper.xyz.y + (f32)entry->height);
    lower.xyz.z = position[2];
    lower_uv.xyz.x = (f32)entry->width;
    lower_uv.xyz.y = (f32)entry->height;
    lower_uv.xyz.z = one;

    set_resource_translation_context(resource, translation);
    descriptor = (((u64)(s64)(entry->width - 1)) << 14) | 0xA |
                 (((u64)(s64)(entry->height - 1)) << 34);
    FUN_00136e80(0x40000C26, 0, selection, 0x44, descriptor);
    emit_transformed_render_vertex(&upper, color.values, &upper_uv);
    emit_transformed_render_vertex(&lower, color.values, &lower_uv);

    upper.xyz.y -= one;
    lower.xyz.y -= one;
    lower.xyz.z -= one;
    color.values[3] = 0.25f;
    emit_transformed_render_vertex(&upper, color.values, &upper_uv);
    emit_transformed_render_vertex(&lower, color.values, &lower_uv);

    upper.xyz.y += 2.0f;
    lower.xyz.y += 2.0f;
    lower.xyz.z -= one;
    emit_transformed_render_vertex(&upper, color.values, &upper_uv);
    emit_transformed_render_vertex(&lower, color.values, &lower_uv);
    flush_render_packet_batch();
    update_gs_display_mode(display);
}


