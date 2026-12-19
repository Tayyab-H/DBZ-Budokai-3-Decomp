#include "m2c_prelude.h"

M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
M2C_UNK memset_001258f8();
s32 register_tcb();
M2C_UNK set_global_flag_004705F8();
extern void *D_004707E0;
extern char D_0046B470[];
extern void FUN_0026d230();

void FUN_0026e330(void)
{
  *((s32 *) (((s8 *) D_004707E0) + 0x18)) = register_tcb(&FUN_0026d230, 0, 0x3100, 0x200, 1, D_0046B470);
  memset_001258f8((*((s32 *) (((s8 *) D_004707E0) + 0x18))) + 0x30, 0, 0x1C);
  set_global_flag_004705F8();
  call_sif_rpc_operation_0x21(-1);
  call_sif_rpc_operation_0x14(0);
  cleanup_audio_routes(-1);
}

