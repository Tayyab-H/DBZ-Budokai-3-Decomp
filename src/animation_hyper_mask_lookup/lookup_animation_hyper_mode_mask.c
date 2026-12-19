#include "m2c_prelude.h"

extern M2C_UNK D_004565B0[];
extern u8 *D_0047091C;

s32 lookup_animation_hyper_mode_mask(void) {
    s32 temp_v0;

    if (D_0047091C != NULL) {
        temp_v0 = M2C_FIELD(D_0047091C, s32 *, 0xC);
        if ((temp_v0 >= 0) && (temp_v0 < 0x22)) {
            return ((s32 *)D_004565B0)[temp_v0];
        }
    }
    return 0;
}
