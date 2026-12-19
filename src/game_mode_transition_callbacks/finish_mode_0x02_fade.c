#include "m2c_prelude.h"

M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705FC;
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];

void finish_mode_0x02_fade(void) {
    s32 var_v1;

    if ((*D_004B4BB1) != 0) {
        initialize_game_mode_runtime((*D_004B4BB2));
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    if ((var_v1 == 0) && (D_004705FC != 0)) {
        initialize_game_mode_runtime(4);
    }
}
