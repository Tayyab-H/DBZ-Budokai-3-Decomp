#include "m2c_prelude.h"

typedef union SceneQuadColor {
    u128 alignment;
    f32 rgba[4];
} SceneQuadColor;
typedef union SceneQuadPosition {
    u128 alignment;
    struct { f32 x, y, z, w; } xyzw;
} SceneQuadPosition;
typedef union SceneQuadTexcoord {
    u128 alignment;
    struct { f32 x, y, z; } xyz;
} SceneQuadTexcoord;
typedef struct SceneQuadEntry {
    u8 pad00[0x10];
    s16 width, height;
} SceneQuadEntry;
typedef struct SceneQuadResource {
    u8 pad00[0x14];
    u32 selection_table;
} SceneQuadResource;

extern f32 D_0047042C, D_00470430;
extern u8 *D_00470848;
extern u32 update_gs_display_mode(u32);
extern void set_resource_translation_context(const void *, u32);
extern void FUN_00136e80(u32, const void *, s32, s32, u64);
extern void append_two_projected_render_records(const f32 *, const f32 *);
extern void emit_transformed_render_vertex(const void *, const f32 *, const void *);
extern void flush_render_packet_batch(void);

void FUN_002880b0(s32 row)
{
    SceneQuadColor color;
    SceneQuadPosition upper, lower;
    SceneQuadTexcoord upper_uv, lower_uv;
    u32 display;
    const u8 *base;
    const s32 *offsets;
    const SceneQuadEntry *entry;
    f32 *green;
    f32 *upper_y, *upper_z;
    f32 *alpha;
    f32 *lower_y, *lower_z;
    f32 one = 1.0f;
    f32 half = 0.5f;

    display = update_gs_display_mode(0);
    color.rgba[0] = 0.0f;
    green = &color.rgba[1];
    *green = 0.0f;
    color.rgba[2] = one;
    alpha = &color.rgba[3];
    *alpha = one;

    upper.xyzw.x = D_0047042C / 2.0f - 40.0f;
    upper_y = &upper.xyzw.y;
    *upper_y = (64.0f + D_00470430 / 2.0f) - 22.0f;
    upper_z = &upper.xyzw.z;
    *upper_z = 90.0f;
    upper.xyzw.w = one;
    lower.xyzw.x = 80.0f + upper.xyzw.x;
    lower_y = &lower.xyzw.y;
    *lower_y = 44.0f + *upper_y;
    lower_z = &lower.xyzw.z;
    *lower_z = *upper_z;
    lower.xyzw.w = one;
    FUN_00136e80(0x100, color.rgba, -1, 0, 0);
    append_two_projected_render_records(&upper.xyzw.x, &lower.xyzw.x);
    flush_render_packet_batch();

    base = D_00470848;
    offsets = (const s32 *)(base + ((const SceneQuadResource *)base)->selection_table);
    entry = (const SceneQuadEntry *)(base + offsets[33]);
    color.rgba[0] = one;
    *green = one;
    color.rgba[2] = one;
    *alpha = one;
    upper.xyzw.x = (D_0047042C / 2.0f - half * (f32)entry->width) - half;
    *upper_y = ((64.0f + D_00470430 / 2.0f) - half * (f32)entry->height) - half;
    *upper_z = 80.0f;
    upper_uv.xyz.x = 0.0f;
    upper_uv.xyz.y = 0.0f;
    upper_uv.xyz.z = one;
    lower.xyzw.x = half + (upper.xyzw.x + (f32)entry->width);
    *lower_y = half + (*upper_y + (f32)entry->height);
    *lower_z = 80.0f;
    lower_uv.xyz.x = (f32)entry->width;
    lower_uv.xyz.y = (f32)entry->height;
    lower_uv.xyz.z = one;
    set_resource_translation_context(base, 0x43322110);
    FUN_00136e80(0x40000C26, 0, 0x21, 0x44,
                 ((u64)(s64)(entry->width - 1) << 14) | 0xAu |
                 ((u64)(s64)(entry->height - 1) << 34));
    emit_transformed_render_vertex(&upper, color.rgba, &upper_uv);
    emit_transformed_render_vertex(&lower, color.rgba, &lower_uv);

    *upper_y -= one;
    *lower_y -= one;
    *lower_z -= one;
    *alpha = 0.25f;
    emit_transformed_render_vertex(&upper, color.rgba, &upper_uv);
    emit_transformed_render_vertex(&lower, color.rgba, &lower_uv);

    *upper_y += 2.0f;
    *lower_y += 2.0f;
    *lower_z -= one;
    emit_transformed_render_vertex(&upper, color.rgba, &upper_uv);
    emit_transformed_render_vertex(&lower, color.rgba, &lower_uv);
    flush_render_packet_batch();

    color.rgba[0] = 0.0f;
    *green = 0.0f;
    color.rgba[2] = 0.0f;
    *alpha = half;
    upper.xyzw.x = D_0047042C / 2.0f - 40.0f;
    *upper_y = (64.0f + D_00470430 / 2.0f) - 22.0f * (f32)row;
    *upper_z = 70.0f;
    lower.xyzw.x = 80.0f + upper.xyzw.x;
    *lower_y = 22.0f + *upper_y;
    *lower_z = 70.0f;
    FUN_00136e80(0x900, color.rgba, -1, 0x44, 0);
    append_two_projected_render_records(&upper.xyzw.x, &lower.xyzw.x);
    flush_render_packet_batch();
    update_gs_display_mode(display);
}
