#include "m2c_prelude.h"

s32 is_phase_in_window_centered_at_180(s32 arg, f32 center);

void FUN_001b9330(u8 *arg0) {
    if (M2C_FIELD(arg0, f32 *, 0xCB8) <= 2.0f) {
        if (is_phase_in_window_centered_at_180(M2C_FIELD(arg0, s32 *, 0x17AC), 180.0f) != 0) {
            M2C_FIELD(arg0, s32 *, 0x17BC) = 0xBE99999A;
            return;
        }
        M2C_FIELD(arg0, s32 *, 0x17BC) = 0x3E99999A;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x17BC) = 0;
}
