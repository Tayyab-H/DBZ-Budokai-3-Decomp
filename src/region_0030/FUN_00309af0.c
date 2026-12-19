#include "m2c_prelude.h"

M2C_UNK FUN_0030d180();
M2C_UNK reset_additional_mode_runtime_state();
extern u8 *D_0047098C;

void FUN_00309af0(void) {
    D_0047098C = 0;
    reset_additional_mode_runtime_state();
    FUN_0030d180();
}
