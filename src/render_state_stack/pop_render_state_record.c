#include "m2c_prelude.h"

extern s32 D_004706CC;
extern s32 D_004706D4;

void pop_render_state_record(void) {
    D_004706D4 -= 1;
    D_004706CC -= 0x50;
}
