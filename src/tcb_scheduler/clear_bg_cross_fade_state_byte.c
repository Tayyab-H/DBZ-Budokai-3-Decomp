#include "m2c_prelude.h"

extern void *D_00470570;

void clear_bg_cross_fade_state_byte(void) {
    M2C_FIELD(D_00470570, s8 *, 0x8975) = 0;
}
