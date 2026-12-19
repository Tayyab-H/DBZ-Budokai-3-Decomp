#include "m2c_prelude.h"

M2C_UNK FUN_0029cdb0();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void finish_mode_0x06_request();

void dispatch_mode_0x06_from_mode_0x0d_followup(u8 *arg0) {
    M2C_UNK *var_v0;
    s32 var_v1;

    if ((*D_004B4BB1) != 0) {
        initialize_game_mode_runtime((*D_004B4BB2));
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    if ((var_v1 == 0) && (D_004705FC != 0)) {
        var_v0 = (&finish_mode_0x06_request == NULL) ? NULL : &finish_mode_0x06_request;
        {
            s8 *queued = D_004B4BB0;
            s8 next = 1;
            M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v0;
            *queued = next;
        FUN_0029cdb0();
        }
    }
}
