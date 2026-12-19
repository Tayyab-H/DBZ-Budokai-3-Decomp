#include "m2c_prelude.h"

extern s32 D_004708C0;

void mask_and_set_render_feature_flags(s32 arg0, s32 arg1) {
    D_004708C0 &= arg0;
    D_004708C0 |= arg1;
}
