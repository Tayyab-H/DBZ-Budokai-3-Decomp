#include "m2c_prelude.h"
#include "character_light_callbacks.h"

extern const f32 *get_render_source_vector(void);

void character_light_update_mode_0(CharacterLightTransformOwner *owner)
{
    if (owner->mode0_enabled != 0) {
        const f32 *source = get_render_source_vector();
        MotionVector4 *out = &owner->transform_record->output_vector;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(out)
        }
    }
}
