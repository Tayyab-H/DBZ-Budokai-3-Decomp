#include "m2c_prelude.h"

M2C_UNK FUN_0028eb40();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
M2C_UNK set_global_flag_004705F8();
extern void *D_005AA574[];
extern void FUN_002984a0();

void FUN_00298770(s32 arg0)
{
  s16 temp_a0;
  temp_a0 = *((s16 *) (((s8 *) D_005AA574[0]) + 4));
  if (temp_a0 == 3)
  {
    set_global_flag_004705F8(temp_a0);
    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    FUN_0028eb40(arg0, 0xA, &FUN_002984a0, 0);
  }
}

