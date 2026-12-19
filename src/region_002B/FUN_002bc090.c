#include "m2c_prelude.h"

s32 FUN_0022bf80();
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_record();
extern void *D_00470910;
extern void FUN_002bc250();

void FUN_002bc090(void *arg0) {
    void *var_v1;
    s32 temp_a0;
    s32 temp_a0_2;

    if (FUN_0022bf80(M2C_FIELD(D_00470910, s32 *, 0x1C0)) == 0xFF) {
        temp_a0 = M2C_FIELD(D_00470910, s32 *, 0x1C0);
        if (temp_a0 != 0) {
            collect_render_node_graph(temp_a0, 1);
            M2C_FIELD(D_00470910, s32 *, 0x1C0) = 0;
        }
        temp_a0_2 = M2C_FIELD(D_00470910, s32 *, 0xA8);
        if (temp_a0_2 != 0) {
            retire_tcb_record(temp_a0_2);
            M2C_FIELD(D_00470910, s32 *, 0xA8) = 0;
        }
        var_v1 = &FUN_002bc250;
        if (&FUN_002bc250 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
    }
}
