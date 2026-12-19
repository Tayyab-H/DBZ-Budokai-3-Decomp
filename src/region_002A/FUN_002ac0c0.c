#include "m2c_prelude.h"

M2C_UNK call_sif_rpc_operation_0x21();

s32 FUN_002ac0c0(void *arg0, void *arg1) {
    (void)arg0;
    call_sif_rpc_operation_0x21(*M2C_FIELD(arg1, s32 **, 0x2C));
    return 1;
}
