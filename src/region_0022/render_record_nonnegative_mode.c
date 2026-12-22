#include "m2c_prelude.h"

typedef union PositiveVector {
    u128 aligned;
    f32 v[4];
} PositiveVector;
typedef struct PositiveTextureRect {
    f32 u0, v0, u1, v1;
} PositiveTextureRect;
typedef struct PositiveEndpoints {
    PositiveVector first, second;
} PositiveEndpoints;
typedef struct PositiveRenderRecord {
    f32 angle;
    u32 flags;
    s32 blend;
    u32 clip;
    u8 *resource;
    s32 resource_flags;
    s16 resource_id;
    s16 resource_group;
    u8 red, green, blue, alpha;
    PositiveVector position;
    f32 x0, y0, x1, y1;
    PositiveTextureRect texture;
    PositiveVector color;
} PositiveRenderRecord;

extern u32 D_004703DC;
extern s32 D_00470714;
extern u8 *D_00470704;
extern s32 D_0047070C, D_00470708, D_00470238;
extern f32 D_00470718, D_0047071C;
extern void set_resource_translation_context(u8 *, s32);
extern u32 update_gs_display_mode(u32);
extern void FUN_00136870(s32, s32, const f32 *, s32, u64, u64);
extern void FUN_00136e80(u32, const void *, s32, u64, u64);
extern void append_render_packet_record(s32, s32);
extern void append_vu_render_record(const f32 *, const f32 *);
extern void lookup_phase_sine_cosine(u32, f32 *, f32 *);
extern void flush_render_packet_batch(void);

void render_record_nonnegative_mode(PositiveRenderRecord *r)
{
    f32 sine, cosine;
    PositiveTextureRect texture;
    PositiveEndpoints rotated;
    PositiveEndpoints rotated_uv;
    PositiveEndpoints straight;
    PositiveEndpoints straight_uv;
    u32 state_flags;
    s32 packet_enabled;
    u64 clip_register;
    u64 blend_register;
    u32 rgb;
    f32 angle, zero;

    texture = r->texture;
    {
        u8 *resource = r->resource;
        if (resource != 0) {
            s32 group = r->resource_group;
            s32 flags = r->resource_flags;
            D_00470704 = resource;
            D_0047070C = flags;
            D_00470708 = group;
            set_resource_translation_context(resource, flags);
            D_00470238 = group;
        } else {
            r->resource = D_00470704;
            r->resource_group = (s16)D_00470708;
        }
    }

    state_flags = 0x40000124u;
    /* Stock timeline color keys use blend 1, 2 or 3; zero selects an unblended packet. */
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

    if (r->clip != 0) {
        s32 umin, vmin, vmax, umax;
        f32 u0, u1;
        f32 v0, v1;
        u1 = r->texture.u1;
        u0 = r->texture.u0;
        if (u0 < u1) {
            umin = (s32)u0;
            umax = (s32)(u1 - 1.0f);
        } else {
            umin = (s32)u1;
            umax = (s32)(u0 - 1.0f);
        }
        v1 = r->texture.v1;
        v0 = r->texture.v0;
        if (v0 < v1) {
            vmin = (s32)v0;
            vmax = (s32)(v1 - 1.0f);
        } else {
            vmin = (s32)v1;
            vmax = (s32)(v0 - 1.0f);
        }
        clip_register = ((u64)(s64)umin << 4) | 0xAu | ((u64)(s64)umax << 14) |
            ((u64)(s64)vmin << 24) | ((u64)(s64)vmax << 34);
    } else {
        clip_register = r->clip;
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
        f32 *left_v;
        f32 *right_u;
        f32 *right_x;
        f32 *right_v;

        FUN_00136870(1, state_flags, r->color.v, r->resource_id, blend_register, clip_register);
        if (packet_enabled)
            append_render_packet_record(rgb, r->alpha);
        lookup_phase_sine_cosine((u32)(s32)(s16)(s32)(32768.0f * r->angle / 180.0f), &sine, &cosine);

        left_y = &rotated.first.v[1];
        right_x = &rotated.second.v[0];
        right_y = &rotated.second.v[1];
        left_v = &rotated_uv.first.v[1];
        right_u = &rotated_uv.second.v[0];
        right_v = &rotated_uv.second.v[1];
        {
            f32 sin_y, cos_y, phase_sin, phase_cos, y_value, x_value;
            f32 v;
            y_value = r->y0;
            phase_sin = sine;
            phase_cos = cosine;
            sin_y = y_value * phase_sin;
            cos_y = y_value * phase_cos;
            x_value = r->x0;
            rotated.first.v[0] = (r->position.v[0] + x_value * phase_cos) - sin_y;
            {
                f32 y = r->position.v[1] + x_value * phase_sin;
                *left_y = y + cos_y;
            }
            rotated.first.v[2] = r->position.v[2];
            rotated.first.v[3] = 1.0f;
            v = texture.v0;
            rotated_uv.first.v[0] = texture.u0;
            *left_v = v;
            rotated_uv.first.v[2] = 1.0f;
            x_value = r->x1;
            *right_x = (r->position.v[0] + x_value * phase_cos) - sin_y;
            {
                f32 y = r->position.v[1] + x_value * phase_sin;
                *right_y = y + cos_y;
            }
            rotated.second.v[2] = r->position.v[2];
            rotated.second.v[3] = 1.0f;
            *right_u = texture.u1;
            *right_v = v;
            rotated_uv.second.v[2] = 1.0f;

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
            append_vu_render_record(rotated.first.v, rotated_uv.first.v);
            append_vu_render_record(right_x, right_u);
        }
        {
            f32 sin_y, cos_y, phase_sin, phase_cos, y_value, x_value;
            f32 v;
            y_value = r->y1;
            phase_sin = sine;
            phase_cos = cosine;
            sin_y = y_value * phase_sin;
            cos_y = y_value * phase_cos;
            x_value = r->x0;
            rotated.first.v[0] = (r->position.v[0] + x_value * phase_cos) - sin_y;
            {
                f32 y = r->position.v[1] + x_value * phase_sin;
                *left_y = y + cos_y;
            }
            v = texture.v1;
            *left_v = v;
            x_value = r->x1;
            *right_x = (r->position.v[0] + x_value * phase_cos) - sin_y;
            {
                f32 y = r->position.v[1] + x_value * phase_sin;
                *right_y = y + cos_y;
            }
            *right_v = v;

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
            append_vu_render_record(rotated.first.v, rotated_uv.first.v);
            append_vu_render_record(right_x, right_u);
        }
    } else {
        f32 *left_y;
        f32 *right_x;
        f32 *right_y;
        f32 *right_u;
        FUN_00136e80(state_flags, r->color.v, r->resource_id, blend_register, clip_register);
        if (packet_enabled)
            append_render_packet_record(rgb, r->alpha);

        left_y = &straight.first.v[1];
        right_x = &straight.second.v[0];
        right_y = &straight.second.v[1];
        right_u = &straight_uv.second.v[0];
        straight.first.v[0] = r->position.v[0] + r->x0;
        *left_y = r->position.v[1] + r->y0;
        straight.first.v[2] = r->position.v[2];
        straight.first.v[3] = 1.0f;
        straight_uv.first.v[0] = texture.u0;
        straight_uv.first.v[2] = 1.0f;
        straight_uv.first.v[1] = texture.v0;
        *right_x = r->position.v[0] + r->x1;
        *right_y = r->position.v[1] + r->y1;
        straight.second.v[2] = r->position.v[2];
        straight.second.v[3] = 1.0f;
        *right_u = texture.u1;
        straight_uv.second.v[2] = 1.0f;
        straight_uv.second.v[1] = texture.v1;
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
        append_vu_render_record(straight.first.v, straight_uv.first.v);
        append_vu_render_record(right_x, right_u);
    }
    flush_render_packet_batch();
}
