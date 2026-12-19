#include "m2c_prelude.h"

M2C_UNK FUN_002f03d0();
M2C_UNK reset_additional_mode_runtime_state();
extern s32 D_00470988;

void FUN_00308830(void) {
    D_00470988 = 0;
    reset_additional_mode_runtime_state();
    FUN_002f03d0();
}
