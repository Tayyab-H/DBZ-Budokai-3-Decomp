#include "m2c_prelude.h"

s32 audio_routes_all_report_state_3();
M2C_UNK set_audio_route_state();

s32 FUN_002aba70(u8 *arg0, u8 *arg1) {
    s32 *temp_s0;

    temp_s0 = M2C_FIELD(arg1, s32 **, 0x2C);
    if (M2C_FIELD(M2C_FIELD(arg0, u8 **, 0), s32 *, 0xC) == 3) {
        return 3;
    }
    if (audio_routes_all_report_state_3(*temp_s0) == 0) {
        return 3;
    }
    set_audio_route_state(*temp_s0, 0);
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    return 1;
}
