#include "m2c_prelude.h"

M2C_UNK FUN_00143e70();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();

void FUN_001e9d10(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        FUN_00143e70(var_s0, -1, 1);
        var_s0 += 1;
    } while (var_s0 < 7);
    call_sif_rpc_operation_0x14(-1);
    call_sif_rpc_operation_0x21(-1);
}
