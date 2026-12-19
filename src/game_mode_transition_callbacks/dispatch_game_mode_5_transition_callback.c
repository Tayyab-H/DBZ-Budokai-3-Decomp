#include "m2c_prelude.h"

M2C_UNK FUN_00264fb0();
M2C_UNK FUN_00269980();
M2C_UNK FUN_0026e4a0();
M2C_UNK FUN_0029cdf0();
M2C_UNK FUN_002b9850();
M2C_UNK FUN_002c4140();
M2C_UNK FUN_002e18d0();
M2C_UNK initialize_game_mode_runtime();
M2C_UNK queue_scene_effect_resource_pair();
extern s32 D_00470600;
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void dispatch_game_mode_5_followup_callback();

void dispatch_game_mode_5_transition_callback(u8 *arg0) {
    M2C_UNK *var_v1_2;
    s32 var_v1;

    if ((*D_004B4BB1) != 0) {
        initialize_game_mode_runtime((*D_004B4BB2));
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    if ((var_v1 == 0) && (D_00470600 != -1)) {
        var_v1_2 = &dispatch_game_mode_5_followup_callback;
        if (&dispatch_game_mode_5_followup_callback == NULL) {
            var_v1_2 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1_2;
        switch (D_00470600) {                       /* irregular */
        case 6:
            FUN_0029cdf0(D_00470600);
            return;
        case 16:
            FUN_002c4140(D_00470600);
            return;
        case 19:
            FUN_002b9850(D_00470600);
            return;
        case 28:
            FUN_002e18d0(D_00470600);
            return;
        case 22:
            FUN_0026e4a0(D_00470600);
            return;
        case 4:
            FUN_00264fb0(D_00470600);
            return;
        case 14:
            FUN_00269980(D_00470600);
            return;
        case 23:
            queue_scene_effect_resource_pair(D_00470600);
            break;
        }
    }
}
