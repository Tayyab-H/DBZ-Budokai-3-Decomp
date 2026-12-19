#include "m2c_prelude.h"

s32 FUN_001ea230();

s32 is_character_animation_action_eligible(void *arg0) {
    s32 temp_v1;
    s32 var_s0;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0xB9C);
    var_s0 = 0;
    switch (temp_v1) {                              /* irregular */
    case 32:
        if (FUN_001ea230() == 0) {
            var_s0 = 1;
        }
        break;
    case 41:
        var_s0 = 1;
        break;
    }
    return var_s0;
}
