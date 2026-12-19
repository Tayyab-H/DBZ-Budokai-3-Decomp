#include "m2c_prelude.h"

M2C_UNK FUN_0030f220();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void advance_mode_0x0b_handoff();

void dispatch_mode_0x0b_followup(u8 *arg0) {
    M2C_UNK *var_v0;
    s32 var_v1;

    if ((*D_004B4BB1) != 0) {
        initialize_game_mode_runtime((*D_004B4BB2));
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    if ((var_v1 == 0) && (D_004705FC != 0)) {
        var_v0 = (&advance_mode_0x0b_handoff == NULL) ? NULL : &advance_mode_0x0b_handoff;
        {
            s8 *queued = D_004B4BB0;
            s8 next = 1;
            M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v0;
            *queued = next;
        FUN_0030f220();
        }
    }
}
