#include "m2c_prelude.h"

M2C_UNK begin_fade_decrement();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
s32 register_tcb();
M2C_UNK set_global_flag_004705F8();
extern s32 D_00470950;
extern char D_0046F5F0[];
extern void FUN_002e9f70();

void FUN_002ea000(void)
{
  D_00470950 = register_tcb(&FUN_002e9f70, 0, 0x1000, 0x200, 1, D_0046F5F0);
  set_global_flag_004705F8();
  call_sif_rpc_operation_0x21(-1);
  call_sif_rpc_operation_0x14(0);
  cleanup_audio_routes(-1);
  begin_fade_decrement(-1, 0);
}

