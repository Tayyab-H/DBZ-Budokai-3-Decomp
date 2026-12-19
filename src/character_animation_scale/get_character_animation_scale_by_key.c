#include "m2c_prelude.h"

s32 find_character_animation_scale_key_index();
extern u8 *D_0058D4D0[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14], gap at: 0x8. */
f32 get_character_animation_scale_by_key(void) {
    f32 var_f20;
    u8 *temp_v0;

    var_f20 = 0.0f;
    temp_v0 = D_0058D4D0[find_character_animation_scale_key_index()];
    if (temp_v0 != NULL) {
        var_f20 = M2C_FIELD(temp_v0, f32 *, 0x3C);
    }
    return var_f20;
}
