#include "m2c_prelude.h"

M2C_UNK FUN_0026d570();
s32 audio_routes_all_report_state_0_or_5();
extern void FUN_00279e60();

void FUN_00279cd0(void *arg0) {
    void (*var_v1)();

    M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) + 1);
    if (audio_routes_all_report_state_0_or_5(1) & 5) {
        FUN_0026d570(1);
        var_v1 = &FUN_00279e60;
        if (&FUN_00279e60 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, void (**)(), 0x1C) = var_v1;
    }
}
