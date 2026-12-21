#include "m2c_prelude.h"
#include "vector_math.h"
#include "motion_object.h"

/* Frames contain a timing word and four single-precision components. */

typedef struct {
    u32 frame;
    f32 color[4];
} ParticleColorFrame;

typedef struct {
    u8 pad00[8];
    u32 flags;
    u8 pad0c[0x24];
    f32 position_offset[4];
    f32 fixed_orientation[4];
    u8 pad50[4];
    f32 first;
    f32 velocity_scale;
    f32 scale_base, scale_range;
    u8 pad64[4];
    f32 field68;
    u8 pad6c[4];
    f32 fixed_direction[4];
    f32 origin[4];
    u8 pad90[0x18];
    f32 fixed_color[4];
    u8 padb8[0xC];
    u32 frame_count;
} ParticleSource;

typedef struct {
    u8 pad00[8];
    f32 first;
    u32 flags;
    f32 position[4];
    f32 velocity[4];
    f32 orientation[4];
    f32 direction[4];
    f32 origin[4];
    f32 color[4];
    f32 scale, field74;
    f32 frame_time;
    u32 frame_index;
} Particle;

typedef struct {
    u8 pad00[8];
    ParticleSource *settings;
    Particle *state;
    u8 *position_a, *velocity_offset, *position_b;
    const f32 *direction;
} ParticleInit;

typedef union { u128 align; f32 v[4]; MotionVector4 vector; } AlignedVector;

extern u32 advance_pseudorandom_state(s32 steps);

void FUN_00204300(ParticleInit *init)
{
    ParticleSource *settings;
    Particle *state;
    u32 flags;
    f32 fraction;
    settings = init->settings;
    state = init->state;

    state->first = -settings->first;
    state->flags = 0;
    state->field74 = settings->field68;
    {
        u8 *d = (u8 *)state->origin;
        u8 *a = (u8 *)settings->origin;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(a)
            sqc2 vf1, 0(d)
        }
    }
    if (state->first < 0.0f)
        state->flags |= 1;
    {
        u8 *a;
        u8 *b = init->position_a;
        u8 *d = (u8 *)state->position;
        a = init->position_b;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
    {
        u8 *d = (u8 *)state->position;
        u8 *b = (u8 *)settings->position_offset;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(d)
            lqc2 vf2, 0(b)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
    {
        const f32 *direction = init->direction;
        f32 scale = settings->velocity_scale;
        scale_vector4(scale, state->velocity, direction);
    }
    {
        u8 *b = init->velocity_offset;
        u8 *d = (u8 *)state->velocity;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(d)
            lqc2 vf2, 0(b)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }

    if (settings->flags & 0x20u) {
        AlignedVector axis;
        axis.v[0] = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f - 0.5f;
        axis.v[1] = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f - 0.5f;
        axis.v[2] = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f - 0.5f;
        axis.v[3] = 1.0f;
        normalize_vector3_in_place(axis.v);
        motion_axis_angle_to_quaternion(
            3.1415927f * (2.0f * ((f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f)),
            (MotionQuaternion *)state->orientation, &axis.vector);
    } else {
        f32 *d = state->orientation;
        const f32 *src = settings->fixed_orientation;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(src)
            sqc2 vf1, 0(d)
        }
    }

    if (settings->flags & 0x40u) {
        state->direction[0] = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f - 0.5f;
        state->direction[1] = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f - 0.5f;
        state->direction[2] = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f - 0.5f;
        state->direction[3] = 1.0f;
        normalize_vector3_in_place(state->direction);
        state->direction[3] = settings->fixed_direction[3];
    } else {
        f32 *d = state->direction;
        const f32 *src = settings->fixed_direction;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(src)
            sqc2 vf1, 0(d)
        }
    }

    fraction = (f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f;
    state->scale = settings->scale_base + settings->scale_range * fraction;
    state->scale *= 0.5f;

    flags = settings->flags;
    if (flags & 0x8000u) {
        const f32 *color;
        state->frame_time = 0.0f;
        state->frame_index = 0;
        if (settings->flags & 0x80000u)
            state->frame_index = advance_pseudorandom_state(32) % settings->frame_count;
        color = ((const ParticleColorFrame *)((const u8 *)settings + state->frame_index * sizeof(ParticleColorFrame) + 0xC8))->color;
        state->color[0] = color[0];
        state->color[1] = color[1];
        state->color[2] = color[2];
        state->color[3] = color[3];
    } else if (flags & 0x2000u) {
        state->color[0] = settings->fixed_color[0];
        state->color[1] = settings->fixed_color[1];
        state->color[2] = settings->fixed_color[2];
        state->color[3] = settings->fixed_color[3];
    } else {
        state->color[0] = 0.0f;
        state->color[1] = 0.0f;
        state->color[2] = 1.0f;
        state->color[3] = 1.0f;
    }

    if ((settings->flags & 0x20000u) && (advance_pseudorandom_state(1) & 1u)) {
        f32 c;
        state->flags |= 8u;
        c = state->color[0];
        state->color[0] = state->color[2];
        state->color[2] = c;
    }
    if ((settings->flags & 0x40000u) && (advance_pseudorandom_state(1) & 1u)) {
        f32 c;
        state->flags |= 0x10u;
        c = state->color[1];
        state->color[1] = state->color[3];
        state->color[3] = c;
    }
}
