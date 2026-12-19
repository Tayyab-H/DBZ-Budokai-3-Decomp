#include "m2c_prelude.h"

extern s32 D_004706D0;
extern s32 D_004706D8;

void pop_render_state_mask(void) {
    D_004706D8 -= 1;
    D_004706D0 -= 4;
}
