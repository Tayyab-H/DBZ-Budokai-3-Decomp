#include "m2c_prelude.h"

M2C_UNK FUN_001ea480();
M2C_UNK FUN_002e2210();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_00470600;
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void dispatch_mode_0x04_followup();

void handle_mode_0x04_transition(u8 *arg0) {
    M2C_UNK *var_v1_2;
    s32 var_v1;

    if ((*D_004B4BB1) != 0) {
        initialize_game_mode_runtime((*D_004B4BB2));
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    if ((var_v1 == 0) && (D_00470600 != -1)) {
        var_v1_2 = &dispatch_mode_0x04_followup;
        if (&dispatch_mode_0x04_followup == NULL) {
            var_v1_2 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1_2;
        switch (D_00470600) {                       /* irregular */
        case 2:
            FUN_002e2210(D_00470600);
            return;
        case 3:
            FUN_001ea480(D_00470600);
            break;
        }
    }
}
