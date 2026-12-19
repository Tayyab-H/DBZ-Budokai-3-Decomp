#include "m2c_prelude.h"

M2C_UNK FUN_0029cdf0();
M2C_UNK FUN_002ecb90();
M2C_UNK FUN_002ecb90();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_00470600;
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void dispatch_mode_0x09_followup();

void follow_mode_0x09_request(u8 *arg0) {
    M2C_UNK *var_v1_2;
    s32 var_v1;

    if ((*D_004B4BB1) != 0) {
        initialize_game_mode_runtime((*D_004B4BB2));
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    if ((var_v1 == 0) && (D_00470600 != -1)) {
        var_v1_2 = &dispatch_mode_0x09_followup;
        if (&dispatch_mode_0x09_followup == NULL) {
            var_v1_2 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1_2;
        switch (D_00470600) {                       /* irregular */
        case 6:
            FUN_0029cdf0(D_00470600);
            break;
        case 8:
            FUN_00299000(D_00470600);
            break;
        case 13:
            break;
        case 10:
            FUN_002ecb90(D_00470600);
            break;
        }
    }
}
