#include "m2c_prelude.h"

s32 FUN_001e9ed0();
M2C_UNK initialize_mode_render_state();
M2C_UNK initialize_render_graph_pool_contents();
extern void FUN_001b0160();

void FUN_001b0380(u8 *arg0) {
    M2C_UNK *var_v1;

    if (FUN_001e9ed0() != 0) {
        initialize_render_graph_pool_contents();
        initialize_mode_render_state();
        var_v1 = &FUN_001b0160;
        if (&FUN_001b0160 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
    }
}
