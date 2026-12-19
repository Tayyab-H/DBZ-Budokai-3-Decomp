#include "m2c_prelude.h"
#include "vector_math.h"

/* Aligned EE vector storage used by the effect initializer. */
typedef union {
    u128 aligned;
    f32 lane[4];
} FxVector;

typedef struct {
    u8 pad00[8];
    u32 options;
    u8 pad0c[0x24];
    FxVector base;
    FxVector velocity;
    u8 pad50[8];
    f32 center_x, center_y, radius_a, radius_b;
    f32 first_x, first_y, last_x, last_y, shift;
} FxLineSettings;

typedef struct {
    u8 pad00[8];
    u32 initial_state;
    s32 parameter;
    FxVector a, b, base, velocity, delta;
} FxLineState;

typedef struct {
    u8 pad00[8];
    const FxLineSettings *settings;
    FxLineState *state;
} FxLineInit;

extern void FUN_0012e890(u32, f32 *, f32 *);
extern u32 advance_pseudorandom_state(s32);

void FUN_00201bd0(FxLineInit *init)
{
    const FxLineSettings *settings = init->settings;
    FxLineState *state = init->state;
    u32 flags = settings->options;
    s32 mode;
    f32 sine, cosine;
    FxVector shift;
    f32 random, spread;

    state->initial_state = 0;
    mode = (s16)(flags & 0xffffu);
    state->parameter = (s16)(flags >> 16);

    if (mode == 0) {
        f32 angle;
        random = (f32)(advance_pseudorandom_state(8) & 0xffu);
        angle = (32768.0f * (3.1415927f * (2.0f * (random / 255.0f)))) / 3.141592f;
        FUN_0012e890((s32)angle, &sine, &cosine);
        state->a.lane[0] = settings->center_x + settings->radius_a * sine;
        state->a.lane[1] = settings->center_y + settings->radius_a * cosine;
        state->a.lane[2] = 0.0f;
        state->a.lane[3] = 1.0f;
        state->b.lane[0] = settings->center_x + settings->radius_b * sine;
        state->b.lane[1] = settings->center_y + settings->radius_b * cosine;
        state->b.lane[2] = 0.0f;
        state->b.lane[3] = 1.0f;
    } else if (mode == 1) {
        f32 *p = shift.lane;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(p)
        }
        shift.lane[0] = settings->last_y - settings->first_y;
        shift.lane[1] = settings->first_x - settings->last_x;
        spread = (f32)(advance_pseudorandom_state(8) & 0xffu);
        (void)scale_normalize_xyz_copy_and_return_length(
            settings->shift * (spread / 255.0f - 0.5f), shift.lane, shift.lane);
        state->a.lane[0] = settings->first_x;
        state->a.lane[1] = settings->first_y;
        state->a.lane[2] = 0.0f;
        state->a.lane[3] = 1.0f;
        state->b.lane[0] = settings->last_x;
        state->b.lane[1] = settings->last_y;
        state->b.lane[2] = 0.0f;
        state->b.lane[3] = 1.0f;
        {
            f32 *a = state->a.lane;
            f32 *v = shift.lane;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(a)
                lqc2 vf2, 0(v)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(a)
            }
        }
        {
            f32 *b = state->b.lane;
            f32 *v = shift.lane;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(b)
                lqc2 vf2, 0(v)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(b)
            }
        }
    }
    state->base.aligned = settings->base.aligned;
    state->base.lane[3] = 0.0f;
    state->velocity.aligned = settings->velocity.aligned;
    random = (f32)(advance_pseudorandom_state(8) & 0xffu);
    state->velocity.lane[3] = 0.5f + 0.5f * (random / 255.0f);
    {
        f32 *delta = state->delta.lane;
        /* VU0 macro code */
        asm {
            sqc2 vf0, 0(delta)
        }
    }
    random = (f32)(advance_pseudorandom_state(8) & 0xffu);
    state->delta.lane[3] = -0.1f * (random / 255.0f) - 0.1f;
}
