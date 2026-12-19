#include "m2c_prelude.h"

M2C_UNK FUN_001b10d0();
M2C_UNK initialize_game_mode_runtime();
M2C_UNK queue_scene_effect_resource_pair();
extern s32 D_00470600;
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern M2C_UNK D_005C9D80[];
extern void dispatch_scene_mode_0x18_followup_callback();

void dispatch_scene_mode_0x18_transition_callback(u8 *arg0) {
    M2C_UNK *var_v1_2;
    s32 var_v1;

    if ((*D_004B4BB1) != 0) {
        initialize_game_mode_runtime((*D_004B4BB2));
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    if ((var_v1 == 0) && (D_00470600 != -1)) {
        var_v1_2 = &dispatch_scene_mode_0x18_followup_callback;
        if (&dispatch_scene_mode_0x18_followup_callback == NULL) {
            var_v1_2 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1_2;
        switch (D_00470600) {                       /* irregular */
        case 23:
            queue_scene_effect_resource_pair(D_00470600);
            return;
        case 25:
            FUN_001b10d0(&(*D_005C9D80), 0);
            break;
        }
    }
}
