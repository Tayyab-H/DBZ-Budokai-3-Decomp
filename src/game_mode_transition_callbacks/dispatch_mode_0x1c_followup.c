#include "m2c_prelude.h"

M2C_UNK FUN_00267c40();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s8 D_004B4B62[];
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern s8 D_004B4BE9[];
extern void advance_mode_0x1c_handoff();

void dispatch_mode_0x1c_followup(u8 *arg0) {
    M2C_UNK *var_v0;
    s32 var_v1;

    if ((*D_004B4BB1) != 0) {
        initialize_game_mode_runtime((*D_004B4BB2));
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    if ((var_v1 == 0) && (D_004705FC != 0)) {
        var_v0 = &advance_mode_0x1c_handoff;
        if (&advance_mode_0x1c_handoff == NULL) {
            var_v0 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v0;
        (*D_004B4BB0) = 0;
        FUN_00267c40((*D_004B4B62), (*D_004B4BE9));
    }
}
