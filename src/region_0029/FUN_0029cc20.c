#include "m2c_prelude.h"

M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
M2C_UNK memcpy_00125740();
M2C_UNK set_global_flag_004705F8();
extern u8 *D_004708BC;
extern M2C_UNK D_004B4C00[];
extern M2C_UNK D_004E6560[];
extern void FUN_0029ca40();

void FUN_0029cc20(u8 *arg0) {
    M2C_UNK *var_v1;
    s16 temp_a0;

    temp_a0 = M2C_FIELD(M2C_FIELD(D_004708BC, u8 **, 4), s16 *, 4);
    if (temp_a0 == 3) {
        set_global_flag_004705F8(temp_a0);
        call_sif_rpc_operation_0x21(-1);
        call_sif_rpc_operation_0x14(0);
        cleanup_audio_routes(-1);
        memcpy_00125740(&(*D_004E6560), &(*D_004B4C00), 0x2B180);
        var_v1 = &FUN_0029ca40;
        if (&FUN_0029ca40 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
    }
}
