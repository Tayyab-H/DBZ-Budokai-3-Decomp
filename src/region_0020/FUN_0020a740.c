#include "m2c_prelude.h"

M2C_UNK dispatch_descriptor_record_phase_callbacks();
extern s32 D_005687C0[];

void FUN_0020a740(s32 arg0) {
    s32 temp_a0;

    temp_a0 = D_005687C0[arg0];
    if (temp_a0 != 0) {
        dispatch_descriptor_record_phase_callbacks(temp_a0);
    }
}
