#include "m2c_prelude.h"

void FUN_0027d820(s32);
M2C_UNK reset_additional_mode_runtime_state();
extern s32 D_00470030;
extern s32 D_00470034;
extern s32 D_00470818;

void FUN_00280470(void) {
    FUN_0027d820(1);
    D_00470818 = 0;
    D_00470030 = -1;
    D_00470034 = -1;
    reset_additional_mode_runtime_state();
}
