#include "m2c_prelude.h"
#include <stdint.h>
#include "character_animation_script_actions.h"
#include "character_animation_state.h"
#include "vector_math.h"

typedef struct {
    f32 scale;
    u32 state_parameter;
    u32 character_index;
} DirectionArguments;
extern u8 *D_00470570;
uint32_t set_character_animation_state_11_direction_script_action(
    uint64_t unused_action_state, ScriptVmContext *context)
{
    const DirectionArguments *args = (const DirectionArguments *)(uintptr_t)context->registers[0][11];
    f32 scale = args->scale;
    u32 state_parameter = args->state_parameter;
    u32 character_index = args->character_index;
    u8 *state = ((u8 **)(D_00470570 + 0x8934))[character_index];
    *(s16 *)(state + 0xcb4) = (s16)state_parameter;
    {
        f32 *direction = (f32 *)(state + 0xd0);
        const u8 *right = *(u8 **)(state + 0x1354) + 0x650;
        const u8 *left = state + 0x650;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left)
            lqc2 vf2, 0(right)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(direction)
        }
    }
    ((f32 *)(state + 0xd0))[1] = 0.0f;
    scale_normalize_xyz_copy_and_return_length(scale,(f32 *)(state + 0xd0),(const f32 *)(state + 0xd0));
    dispatch_character_state_action(state, 0x11);
    return 1;
}
