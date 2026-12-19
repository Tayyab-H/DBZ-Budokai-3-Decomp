#include "m2c_prelude.h"

s32 get_scene_runtime_mode();
extern void FUN_00271af0();

void FUN_002719d0(u8 *arg0) {
    M2C_UNK *var_v1;

    if (get_scene_runtime_mode() == 6) {
        var_v1 = &FUN_00271af0;
        if (&FUN_00271af0 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
    }
}
