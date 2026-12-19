#include "m2c_prelude.h"
#include "scene_runtime_quad_draw.h"
#include "scene_transition_overlay.h"

u32 update_gs_display_mode(u32);
void flush_render_packet_batch(void);
void FUN_00136e80(u32, const void *, s32, s32, u64);
typedef union { u128 alignment; f32 values[4]; } SceneFloatVector;
extern f32 D_0047042C, D_00470430;
void append_two_projected_render_records(const f32 *, const f32 *);

void render_scene_transition_overlay(const void *resource, s32 count,
                                     const f32 *shift, const f32 *extent)
{
    SceneFloatVector color, start, end, marker;
    u32 display = update_gs_display_mode(0);
    f32 width = extent[0];
    f32 height = extent[1];
    f32 half_width, half_height, quarter_height, half_shift_x, half_shift_y;
    half_height = 0.5f * height;
    half_shift_x = 0.5f * shift[0];
    half_shift_y = 0.5f * shift[1];
    half_width = 0.5f * width;
    quarter_height = 0.5f * half_height;

    color.values[0] = 0.0f;
    color.values[1] = 0.0f;
    color.values[2] = 1.0f;
    color.values[3] = 1.0f;
    start.values[0] = D_0047042C / 2.0f - half_width;
    start.values[1] = (D_00470430 / 2.0f + half_shift_y) - half_height;
    start.values[2] = 90.0f;
    start.values[3] = 1.0f;
    end.values[0] = start.values[0] + width;
    end.values[1] = start.values[1] + height;
    end.values[2] = start.values[2];
    end.values[3] = 1.0f;
    FUN_00136e80(0x100, color.values, -1, 0, 0);
    append_two_projected_render_records(start.values, end.values);
    flush_render_packet_batch();

    marker.values[0] = D_0047042C / 2.0f + half_shift_x;
    marker.values[1] = (D_00470430 / 2.0f + half_shift_y) - quarter_height;
    marker.values[2] = 80.0f;
    marker.values[3] = 1.0f;
    emit_scene_runtime_resource_quad(resource, 1, 0x80000, marker.values);
    marker.values[0] = D_0047042C / 2.0f + half_shift_x;
    marker.values[1] = quarter_height + (D_00470430 / 2.0f + half_shift_y);
    marker.values[2] = 80.0f;
    marker.values[3] = 1.0f;
    emit_scene_runtime_resource_quad(resource, 2, 0x80000, marker.values);

    color.values[0] = 0.0f;
    color.values[1] = 0.0f;
    color.values[2] = 0.0f;
    color.values[3] = 0.5f;
    start.values[0] = D_0047042C / 2.0f - half_width;
    start.values[1] = (D_00470430 / 2.0f + half_shift_y) - half_height * (f32)count;
    start.values[2] = 70.0f;
    end.values[0] = start.values[0] + width;
    end.values[1] = start.values[1] + half_height;
    end.values[2] = 70.0f;
    FUN_00136e80(0x900, color.values, -1, 0x44, 0);
    append_two_projected_render_records(start.values, end.values);
    flush_render_packet_batch();
    update_gs_display_mode(display);
}


