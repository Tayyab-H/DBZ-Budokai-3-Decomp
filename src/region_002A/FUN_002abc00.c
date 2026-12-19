#include "m2c_prelude.h"

s32 audio_routes_all_report_state_0_or_5();

s32 FUN_002abc00(void *arg0, void *arg1) {
    s32 *temp_a1;

    temp_a1 = M2C_FIELD(arg1, s32 **, 0x2C);
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0xC) == 3) {
        return 3;
    }
    if (audio_routes_all_report_state_0_or_5(*temp_a1, temp_a1) != 0) {
        return 3;
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    return 1;
}
