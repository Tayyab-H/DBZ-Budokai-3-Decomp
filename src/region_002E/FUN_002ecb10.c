#include "m2c_prelude.h"

M2C_UNK FUN_0028eb40();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
s32 register_tcb(void *fn, s32 a1, s32 a2, s32 a3, s32 a4, void *a5);
M2C_UNK set_global_flag_004705F8();
extern s32 D_00470960;
extern u8 D_0046F6B8[];
extern void FUN_002ec850();
extern void FUN_002ec9b0();

void FUN_002ecb10(void)
{
  set_global_flag_004705F8();
  call_sif_rpc_operation_0x21(-1);
  call_sif_rpc_operation_0x14(0);
  cleanup_audio_routes(-1);
  D_00470960 = register_tcb(&FUN_002ec850, 0, 0xA000, 2, 0x80000, D_0046F6B8);
  FUN_0028eb40(D_00470960, 1, &FUN_002ec9b0, 0);
}

