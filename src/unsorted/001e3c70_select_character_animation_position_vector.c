#include "m2c_prelude.h"
#include <stddef.h>
typedef union { u128 aligned; f32 lane[4]; } AnimationPositionVector;
typedef struct {
    u8 pad00[0x650];
    AnimationPositionVector stored[2];
    u8 pad670[0x104];
    f32 default_y;
    u8 pad778[0x10A0];
    f32 override_y;
    s16 override_enabled;
    u8 pad181E[0x7DA];
    s8 active_slot;
    u8 pad1FF9[0x15];
    s8 selector;
} AnimationPositionState;
typedef char AnimationPositionLayout[
    (offsetof(AnimationPositionState, stored) == 0x650 &&
     offsetof(AnimationPositionState, default_y) == 0x774 &&
     offsetof(AnimationPositionState, override_enabled) == 0x181C &&
     offsetof(AnimationPositionState, selector) == 0x200E) ? 1 : -1];

void select_character_animation_position_vector(void *animation_state, f32 destination[4])
{
    AnimationPositionState *state = (AnimationPositionState *)animation_state;
    AnimationPositionVector selected;
    s32 selector = state->selector;
    if (selector == -1) {
        AnimationPositionVector *value = &selected;
        const AnimationPositionVector *previous = &state->stored[1];
        /* VU0: preserve XYZ and the original fourth lane before blending height. */
        asm volatile {
            lqc2 vf1, 0(previous)
            sqc2 vf1, 0(value)
        }
        selected.lane[1] = 0.5f * (selected.lane[1] + state->default_y);
        if ((s8)state->active_slot != -1 && state->override_enabled != 0)
            selected.lane[1] = 0.5f * (selected.lane[1] + state->override_y);
    } else {
        /* The signed offset is relative to the actor inside the render arena. */
        const u8 *source = (const u8 *)((u32)state + (u32)selector * 0x10u + 0x650u);
        AnimationPositionVector *value = &selected;
        /* VU0: take the original four-lane position selected by the signed index. */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(value)
        }
    }
    {
        f32 delta = selected.lane[1] - destination[1];
        f32 distance = (delta < 0.0f) ? -delta : delta;
        if (distance <= 6.0f) selected.lane[1] = destination[1];
    }
    {
        const AnimationPositionVector *value = &selected;
        /* VU0: publish the selected vector. */
        asm volatile {
            lqc2 vf1, 0(value)
            sqc2 vf1, 0(destination)
        }
    }
}
