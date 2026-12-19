#include "m2c_prelude.h"

extern u8 *D_004706D0;
extern s32 D_004706D8;

void push_render_state_mask(s32 arg0, s32 arg1) {
    u8 *temp_a3;

    temp_a3 = D_004706D0;
    D_004706D0 = temp_a3 + 4;
    M2C_FIELD(temp_a3, s32 *, 4) = (s32) (M2C_FIELD(temp_a3, s32 *, 4) & ~arg0);
    M2C_FIELD(temp_a3, s32 *, 4) = (s32) (M2C_FIELD(temp_a3, s32 *, 4) | arg0);
    M2C_FIELD(temp_a3, s32 *, 4) = (s32) (M2C_FIELD(temp_a3, s32 *, 4) & ~arg1);
    D_004706D8 += 1;
}
