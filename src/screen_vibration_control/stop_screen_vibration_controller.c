#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
extern s32 D_00470580;

s32 stop_screen_vibration_controller(void *arg0, void *arg1) {
    s32 temp_a0;

    temp_a0 = *(&D_00470580 + *M2C_FIELD(arg1, s32 **, 0x2C));
    if (temp_a0 == 0) {
        return 1;
    }
    retire_tcb_record(temp_a0);
    return 1;
}
