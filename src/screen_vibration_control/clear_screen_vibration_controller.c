#include "m2c_prelude.h"

M2C_UNK FUN_001a3610();
extern M2C_UNK D_00470580;

void clear_screen_vibration_controller(void *arg0) {
    s32 *index = (s32 *) ((u8 *) arg0 + 0x30);
    FUN_001a3610(index[1]);
    *(&D_00470580 + *index) = 0;
}
