#include "m2c_prelude.h"

typedef union NegativeVector {
    u128 aligned;
    f32 v[4];
} NegativeVector;
typedef struct NegativeRenderRecord {
    f32 angle;
    u32 flags;
    s32 blend;
    u8 opaque0C[0x10];
    u8 red, green, blue, alpha;
    NegativeVector position;
    f32 x0, y0, x1, y1;
    u8 opaque40[0x10];
    NegativeVector color;
} NegativeRenderRecord;
typedef struct NegativeEndpoints {
    NegativeVector first;
    NegativeVector second;
} NegativeEndpoints;

extern u32 D_004703DC;
extern s32 D_00470714;
extern f32 D_00470718, D_0047071C;
extern u32 update_gs_display_mode(u32);
extern void FUN_00136870(s32, s32, const f32 *, s32, u64, u64);
extern void FUN_00136e80(u32, const void *, s32, u64, u64);
extern void append_render_packet_record(s32, s32);
extern void append_two_projected_render_records(const f32 *, const f32 *);
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);
extern void flush_render_packet_batch(void);

static inline void offset_negative_points(const NegativeRenderRecord *r,
    f32 *x0, f32 *x1, f32 *y0, f32 *y1)
{
    if (r->flags & 8u) {
        f32 dx = D_00470718;
        *x0 += dx;
        *x1 += dx;
    }
    if (r->flags & 0x10u) {
        f32 dy = D_0047071C;
        *y0 += dy;
        *y1 += dy;
    }
}

void render_record_negative_mode(NegativeRenderRecord *r)
{
    f32 sine, cosine;
    NegativeEndpoints rotated;
    NegativeEndpoints straight;
    u32 state_flags = 0x100u;
    s32 packet_enabled;
    u64 blend_register;
    u32 rgb;
    f32 angle, zero;

    /* Stock timeline color keys use blend 1, 2 or 3; zero selects the unblended packet. */
    if (r->blend != 0) {
        state_flags |= 0x800u;
        switch (r->blend) {
        case 1:
            blend_register = 0x44;
            break;
        case 2:
            blend_register = 0x48;
            break;
        case 3:
            blend_register = 0x42;
            break;
        }
    } else {
        state_flags |= 0x1000u;
        blend_register = 0;
    }
    if (r->alpha > 0) {
        packet_enabled = 1;
        state_flags |= 0x8000u;
    } else {
        packet_enabled = 0;
    }
    if (D_00470714 != 0)
        update_gs_display_mode((r->flags & 6u) | (D_004703DC & 1u));
    {
        u32 green = r->green;
        u32 blue = r->blue;
        u32 red;
        angle = r->angle;
        red = r->red;
        zero = 0.0f;
        rgb = (blue << 16) | (red | (green << 8));
    }
    if (angle != zero) {
        f32 *left_y;
        f32 *right_y;
        f32 *right_x;
        FUN_00136870(1, state_flags, r->color.v, -1, blend_register, 0);
        if (packet_enabled)
            append_render_packet_record(rgb, r->alpha);
        lookup_phase_sine_cosine((u32)(s32)(s16)(s32)(32768.0f * r->angle / 180.0f), &sine, &cosine);

        left_y = &rotated.first.v[1];
        right_x = &rotated.second.v[0];
        right_y = &rotated.second.v[1];
        {
        f32 sin_y, cos_y, phase_sin, phase_cos, y_value, x_value;
        y_value = r->y0;
        phase_sin = sine;
        phase_cos = cosine;
        sin_y = y_value * phase_sin;
        cos_y = y_value * phase_cos;
        x_value = r->x0;
        rotated.first.v[0] = (r->position.v[0] + x_value * phase_cos) - sin_y;
        {
            f32 y_value = r->position.v[1] + x_value * phase_sin;
            *left_y = y_value + cos_y;
        }
        rotated.first.v[2] = r->position.v[2];
        rotated.first.v[3] = 1.0f;
        x_value = r->x1;
        *right_x = (r->position.v[0] + x_value * phase_cos) - sin_y;
        {
            f32 y_value = r->position.v[1] + x_value * phase_sin;
            *right_y = y_value + cos_y;
        }
        rotated.second.v[2] = r->position.v[2];
        rotated.second.v[3] = 1.0f;
        if (r->flags & 8u) {
            f32 dx = D_00470718;
            rotated.first.v[0] += dx;
            *right_x += dx;
        }
        if (r->flags & 0x10u) {
            f32 dy = D_0047071C;
            *left_y += dy;
            *right_y += dy;
        }
        append_two_projected_render_records(rotated.first.v, right_x);

        }
        {
        f32 sin_y, cos_y, phase_sin, phase_cos, y_value, x_value;
        y_value = r->y1;
        phase_sin = sine;
        phase_cos = cosine;
        sin_y = y_value * phase_sin;
        cos_y = y_value * phase_cos;
        x_value = r->x0;
        rotated.first.v[0] = (r->position.v[0] + x_value * phase_cos) - sin_y;
        {
            f32 y_value = r->position.v[1] + x_value * phase_sin;
            *left_y = y_value + cos_y;
        }
        x_value = r->x1;
        *right_x = (r->position.v[0] + x_value * phase_cos) - sin_y;
        {
            f32 y_value = r->position.v[1] + x_value * phase_sin;
            *right_y = y_value + cos_y;
        }
        if (r->flags & 8u) {
            f32 dx = D_00470718;
            rotated.first.v[0] += dx;
            *right_x += dx;
        }
        if (r->flags & 0x10u) {
            f32 dy = D_0047071C;
            *left_y += dy;
            *right_y += dy;
        }
        append_two_projected_render_records(rotated.first.v, right_x);
        }
    } else {
        f32 *left_y;
        f32 *right_x;
        f32 *right_y;
        FUN_00136e80(state_flags, r->color.v, -1, blend_register, 0);
        if (packet_enabled)
            append_render_packet_record(rgb, r->alpha);

        left_y = &straight.first.v[1];
        right_x = &straight.second.v[0];
        right_y = &straight.second.v[1];
        straight.first.v[0] = r->position.v[0] + r->x0;
        *left_y = r->position.v[1] + r->y0;
        straight.first.v[2] = r->position.v[2];
        straight.first.v[3] = 1.0f;
        *right_x = r->position.v[0] + r->x1;
        *right_y = r->position.v[1] + r->y1;
        straight.second.v[2] = r->position.v[2];
        straight.second.v[3] = 1.0f;
        if (r->flags & 8u) {
            f32 dx = D_00470718;
            straight.first.v[0] += dx;
            *right_x += dx;
        }
        if (r->flags & 0x10u) {
            f32 dy = D_0047071C;
            *left_y += dy;
            *right_y += dy;
        }
        append_two_projected_render_records(straight.first.v, right_x);
    }
    flush_render_packet_batch();
}
