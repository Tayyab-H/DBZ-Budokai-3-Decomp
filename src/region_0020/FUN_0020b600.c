#include "m2c_prelude.h"
#include "vu_matrix_state.h"
#include "render_state_helpers.h"
#include <stdint.h>

typedef union EffectDrawVector {
    u128 alignment;
    f32 lane[4];
    u32 bits[4];
} EffectDrawVector;

typedef struct EffectDrawTrack {
    u8 opaque_00[0x60];
    EffectDrawVector scale_vector;
} EffectDrawTrack;

typedef struct EffectDrawMotion {
    u8 opaque_00[0x408];
    const f32 (*matrices)[4][4];
    u32 matrix_index;
    u8 opaque_410[8];
    s32 track_count;
} EffectDrawMotion;

typedef struct EffectDrawSlot {
    EffectDrawVector position;
    u8 opaque_010[0x20];
    f32 red, green, blue;
    u8 opaque_03c[4];
    f32 transform[4][4];
    u8 opaque_080[8];
    const void *translation_context;
    u8 opaque_08c[0x10];
    EffectDrawMotion *motion;
    u8 opaque_0a0[0x2044];
    u32 translation_key;
    u32 opaque_20e8;
    u32 flags;
    u8 opaque_20f0[0x30];
    f32 render_alpha_a, render_alpha_b, opacity;
    f32 opaque_212c;
    f32 matrix_scale;
    u8 opaque_2134[8];
    s32 track;
} EffectDrawSlot;

typedef struct EffectDrawFrame {
    EffectDrawVector scales;
    EffectDrawVector colour;
    EffectDrawVector point;
    EffectDrawVector saved_translation;
} EffectDrawFrame;

extern void apply_motion_object_blend(void *, f32, f32);
extern void prepare_resource_transform_matrix(const void *);
extern void set_resource_translation_context(const void *, u32);
extern void set_global_float_quad(f32, f32, f32, f32);
extern void FUN_0020d5c0(void *, const void *, const void *, s32);
extern void queue_zbuf_register_update(u32, u32);
extern s32 install_character_transform_resource_context(const void *);
extern s32 process_resource_transform_object(const void *);
extern f32 scale_angle_by_distance(const f32 *, const f32 *, f32);

extern const EffectDrawVector D_0044BA80[];
extern f32 D_0046FD80;
extern u32 D_00470238;
extern u8 *D_00470570;
extern f32 D_00495718[];
extern f32 D_00495758[];

static inline void apply_optional_colour(const u32 *colour)
{
    if (colour == 0)
        colour = get_render_float_quad_source();
    copy_global_render_float_quad(colour);
}

void FUN_0020b600(EffectDrawSlot *slot)
{
    EffectDrawFrame frame;
    f32 scale;

    apply_motion_object_blend(slot->motion, 0.0f, 1.0f);
    prepare_resource_transform_matrix(slot->motion);
    if (slot->translation_context != 0) {
        D_00470238 = 0;
        set_resource_translation_context(slot->translation_context, slot->translation_key);
    }

    if ((slot->flags & 8u) != 0) {
        update_render_state_words(0x700u, 0, 0, 0x200u, 0);
        set_global_float_quad(slot->red, slot->green, slot->blue, slot->opacity);
    } else {
        update_render_state_words(0x700u, 0, 0, 0x300u, 0);
        set_global_float_quad(1.0f, 1.0f, 1.0f, slot->opacity);
    }

    if ((slot->flags & 0x80u) != 0) {
        save_vu_matrix_and_load_optional(slot->transform);
        {
            EffectDrawVector *out = &frame.saved_translation;
            /* VU0 macro code */
            asm volatile {
                sqc2 vf31, 0(out)
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }
        FUN_0020d5c0(slot->transform, 0, &frame.saved_translation, 7);
    }

    *D_00495718 = slot->render_alpha_a;
    *D_00495758 = slot->render_alpha_b;
    queue_zbuf_register_update(0, 0);
    push_vu_register_state(0);
    transform_vectors_with_vu_matrix(slot->transform);
    scale = slot->matrix_scale;
    scale_active_vu_matrix_xyz_from_scalars(scale, scale, scale);

    if ((slot->flags & 0x20u) != 0) {
        const EffectDrawVector *colour;
        const f32 *origin;
        f32 angle;
        s32 track;
        f32 total;

        update_render_state_words(0x20000000u, 0, 0, 0x20000000u, 0);
        update_render_value_pair_a(1u, 0x42u);
        process_resource_transform_object(slot->motion);
        update_render_value_pair_a(1u, 0x44u);
        update_render_state_words(0, 0x20000000u, 0, 0, 0);
        set_global_float_quad(0.0f, 0.0f, 0.0f, 1.0f);
        update_render_state_words(0x03c00000u, 0, 0, 0x00400000u, 0);
        update_render_state_words(0x700u, 0, 0, 0x200u, 0);
        update_render_state_words(0x10000020u, 0, 0, 0x10000000u, 0);

        {
            const u128 *source = &D_0044BA80->alignment;
            u128 *destination = &frame.colour.alignment;
            *destination = *source;
        }
        install_character_transform_resource_context(slot->motion);
        save_vu_matrix_and_load_optional(slot->motion->matrices[slot->motion->matrix_index]);
        {
            EffectDrawVector *point = &frame.point;
            /* VU0 macro code */
            asm volatile {
                sqc2 vf31, 0(point)
            }
        }
        {
            EffectDrawVector *point = &frame.point;
            const EffectDrawSlot *source = slot;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(point)
                lqc2 vf2, 0(source)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(point)
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }

        origin = *(const f32 **)(D_00470570 + 0x264);
        if (origin == 0)
            angle = D_0046FD80;
        else
            angle = scale_angle_by_distance(frame.point.lane, origin, origin[0x34 / 4]);
        colour = &frame.colour;
        D_0046FD80 = angle;
        apply_optional_colour(colour->bits);

        update_render_state_words(0x13c00720u, 0, 0, 0x10400200u, 0);
        if ((slot->flags & 0x40u) != 0) {
            track = slot->track;
            if (track >= 0 && track < slot->motion->track_count) {
                u32 track_index = (u32)slot->track;
                EffectDrawVector *out = &frame.scales;
                const u8 *motion = (const u8 *)slot->motion;
                const EffectDrawTrack *entry = ((const EffectDrawTrack **)(motion + 8u))[track_index];
                const EffectDrawVector *source = &entry->scale_vector;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    sqc2 vf1, 0(out)
                }
                total = frame.scales.lane[0] + frame.scales.lane[1] + frame.scales.lane[2];
                if (0.0f != total)
                    D_0046FD80 = (3.0f * D_0046FD80) / total;
            }
        }
        process_resource_transform_object(slot->motion);
        set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
        update_render_state_words(0, 0x13c00720u, 0, 0, 0);
        update_render_state_words(0, 0x10000020u, 0, 0, 0);
        update_render_state_words(0, 0x700u, 0, 0, 0);
        update_render_state_words(0, 0x03c00000u, 0, 0, 0);
        set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
    } else {
        process_resource_transform_object(slot->motion);
    }

    pop_vu_register_states(1u);
    *D_00495718 = 0.0f;
    *D_00495758 = 0.0f;
    update_render_state_words(0, 0x700u, 0, 0, 0);
}

