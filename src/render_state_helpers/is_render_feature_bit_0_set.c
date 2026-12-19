#include "m2c_prelude.h"

extern s32 D_004708C0;

s32 is_render_feature_bit_0_set(void) {
    return (D_004708C0 & 1) != 0;
}
