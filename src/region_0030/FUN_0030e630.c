#include "m2c_prelude.h"

M2C_UNK FUN_001f0810();
M2C_UNK FUN_001f0830();
s32 is_hyper_control_transition_pending();

void FUN_0030e630(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    if (is_hyper_control_transition_pending() == 0) {
        M2C_FIELD(temp_s0, s8 *, 0x1C) = 0xA;
        FUN_001f0830(6, 0);
        FUN_001f0810(-1, 0);
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
