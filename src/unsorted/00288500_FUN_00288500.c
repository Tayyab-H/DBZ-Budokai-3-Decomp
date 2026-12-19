#include "m2c_prelude.h"

/* Point and color vectors retain the retail 16-byte load and alignment. */
typedef union { u128 quad; f32 values[4]; } SceneFloatVector;
extern const SceneFloatVector D_00453750, D_00453760;
extern SceneFloatVector D_005AA540;
extern f32 D_0047042C, D_00470430, D_00470884;
extern u32 update_gs_display_mode(u32);
extern s32 update_render_state_token_pair(s32, u32);
extern void FUN_00136e80(u32, const void *, s32, s32, u64);
extern void FUN_001363d0(s32, s32, const f32 *, s32);
extern void append_two_projected_render_records(const f32 *, const f32 *);
extern void append_vu_transform_packet(const f32 *);
extern void flush_render_packet_batch(void);

void FUN_00288500(void)
{
    SceneFloatVector color, start, end;
    u32 display;
    f32 *a;
    f32 *g;
    f32 *b;
    f32 *sy;
    f32 *sz;
    f32 *ey;
    f32 *ez;
    f32 half_width, half_height;
    f32 center_x, center_y;
    s32 state;
    f32 scale;

    start = D_00453750;
    end = D_00453760;
    end.values[0] = D_0047042C;
    ey = &end.values[1];
    *ey = D_00470430;
    display = update_gs_display_mode(0);

    color.values[0] = 0.0f;
    g = &color.values[1];
    *g = 0.0f;
    b = &color.values[2];
    *b = 0.0f;
    a = &color.values[3];
    *a = 0.75f * D_00470884;
    state = update_render_state_token_pair(0, 0x30000);
    FUN_00136e80(0x900, color.values, -1, 0x44, 0);
    append_two_projected_render_records(start.values, end.values);
    flush_render_packet_batch();
    update_render_state_token_pair(0, state);

    color = D_005AA540;
    scale = D_00470884;
    *a *= scale;
    half_width = 270.0f * scale;
    start.values[0] = (center_x = D_0047042C / 2.0f) - half_width;
    half_height = 64.0f * scale;
    sy = &start.values[1];
    *sy = (center_y = D_00470430 / 2.0f - 30.0f) - half_height;
    sz = &start.values[2];
    *sz = 200.0f;
    end.values[0] = center_x + half_width;
    *ey = center_y + half_height;
    ez = &end.values[2];
    *ez = *sz;
    FUN_00136e80(0x900, color.values, -1, 0x44, 0);
    append_two_projected_render_records(start.values, end.values);
    flush_render_packet_batch();

    color.values[0] *= 2.0f;
    if (!(color.values[0] <= 1.0f))
        color.values[0] = 1.0f;
    *g *= 2.0f;
    if (!(*g <= 1.0f))
        *g = 1.0f;
    *b *= 2.0f;
    if (!(*b <= 1.0f))
        *b = 1.0f;

    scale = D_00470884;
    start.values[0] = D_0047042C / 2.0f - 270.0f * scale;
    *sy = D_00470430 / 2.0f - 30.0f - 64.0f * scale;
    *sz = 150.0f;
    end.values[0] = start.values[0];
    *ey = *sy + 128.0f * scale;
    *ez = *sz;
    FUN_001363d0(1, 0x900, color.values, 0x44);
    append_two_projected_render_records(start.values, end.values);
    start.values[0] += 540.0f * D_00470884;
    end.values[0] = start.values[0];
    append_two_projected_render_records(end.values, start.values);
    start.values[0] -= 540.0f * D_00470884;
    append_vu_transform_packet(start.values);
    flush_render_packet_batch();
    update_gs_display_mode(display);
}
