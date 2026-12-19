#include "m2c_prelude.h"
#include "character_light_callbacks.h"

extern s32 get_active_render_direction_pair(void);
extern const f32 *get_derived_render_direction(void);
extern f32 normalize_vector3_in_place(f32 direction[4]);

void character_light_update_mode_3(CharacterLightTransformOwner *state)
{
    f32 direction[4] __attribute__((aligned(16)));
    const f32 (**optional)[4] = state->source_vector_pair_handle;
    const f32 (*pair)[4];
    if (optional != 0)
        pair = *optional;
    else
        pair = 0;
    if (pair == 0)
        pair = (const f32 (*)[4])(u32)get_active_render_direction_pair();

    if (pair != 0) {
        f32 *result = direction;
        const f32 (*other)[4] = pair + 1;
        /* Original VU0 subtraction of the available direction vectors. */
        asm volatile {
            lqc2 vf1, 0(pair)
            lqc2 vf2, 0(other)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(result)
        }
        normalize_vector3_in_place(direction);
    } else {
        const f32 *fallback = get_derived_render_direction();
        f32 *result = direction;
        /* Original VU0 negation of fallback XYZ, retaining W. */
        asm volatile {
            lqc2 vf1, 0(fallback)
            vsub.xyz vf1, vf0, vf1
            sqc2 vf1, 0(result)
        }
    }
    {
        u8 *destination = (u8 *)state->transform_record;
        f32 *source = direction;
        destination += 0x10;
        /* Original VU0 copy to the character light output packet. */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
}
