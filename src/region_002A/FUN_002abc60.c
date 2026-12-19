#include "m2c_prelude.h"

s32 audio_routes_all_report_state_0_or_5();
extern void FUN_002abc00();

s32 FUN_002abc60(u8 *arg0, u8 *arg1) {
    if (audio_routes_all_report_state_0_or_5(*M2C_FIELD(arg1, s32 **, 0x2C)) != 0) {
        return 1;
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &FUN_002abc00;
    return 3;
}
