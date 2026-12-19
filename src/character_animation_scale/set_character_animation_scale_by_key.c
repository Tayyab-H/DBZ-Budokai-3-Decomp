#include "m2c_prelude.h"

s32 find_character_animation_scale_key_index();
extern M2C_UNK D_0058D4D0[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14], gap at: 0x8. */
s32 set_character_animation_scale_by_key(f32 fparg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)((u8 *)D_0058D4D0 + (find_character_animation_scale_key_index() * 4));
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, f32 *, 0x3C) = fparg0;
        return 1;
    }
    return 0;
}
