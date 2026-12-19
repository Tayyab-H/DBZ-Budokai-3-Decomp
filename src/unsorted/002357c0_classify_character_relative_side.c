#include "m2c_prelude.h"

#include "render_data_context.h"
extern u32 advance_pseudorandom_state(s32 step_count);

/* The script-query caller also supplies the context in A1. */
s32 classify_character_relative_side(void *character_state, void *unused_context)
{
    u8 *actor = character_state;
    u8 *peer = *(u8 **)(actor + 0x1354);
    s32 side = 0x13;
    f32 delta[4] __attribute__((aligned(16)));

    (void)unused_context;
    if (*(const volatile s16 *)(g_render_data_base + 0x7E2) != 2) {
        if (((advance_pseudorandom_state(0x20) / 10u) & 1u) == 0)
            goto done;
    }

    {
        f32 *origin = (f32 *)(actor + 0x650);
        f32 *out = delta;
        f32 *other = (f32 *)(peer + 0x650);
        f32 horizontal;
        f32 depth;
        f32 cross;
        /* Original VU0 subtraction of the actor position from its peer. */
        asm volatile {
            lqc2 vf1, 0(other)
            lqc2 vf2, 0(origin)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
        horizontal = delta[2] * origin[0];
        depth = delta[0] * origin[2];
        cross = -(horizontal - depth);
        if (!(cross < 0.0f))
            side = 0x24;
        else
            side = 0x25;
    }
done:
    return side;
}
