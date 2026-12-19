#include "m2c_prelude.h"

M2C_UNK FUN_0026d6a0();
s32 audio_routes_all_report_state_0_or_5();

void FUN_002763b0(u8 *arg0) {
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) + 1);
    if (audio_routes_all_report_state_0_or_5(1) & 5) {
        FUN_0026d6a0();
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
