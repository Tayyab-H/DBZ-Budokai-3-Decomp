#include "m2c_prelude.h"

M2C_UNK begin_fade_decrement();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
extern M2C_UNK D_002E8320[];
extern void **D_0047094C;

void FUN_002e8340(void *arg0)
{
  M2C_UNK *var_v1;
  s32 *new_var3;
  void **temp_s0;
  void *temp_a1;
  temp_s0 = D_0047094C;
  new_var3 = (s32 *) (((s8 *) arg0) + 0x30);
  temp_a1 = *temp_s0;
  if ((*((s16 *) (((s8 *) temp_a1) + 4))) == 3)
  {
    *new_var3 = (s32) (*((s32 *) (((s8 *) temp_a1) + 0x54)));
    *((s32 *) (((s8 *) (*temp_s0)) + 0x54)) = 0;
    release_file_request(*((0, temp_s0)), 0);
    *temp_s0 = (void *) 0;
    dispatch_registered_resource_format(*new_var3);
    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    begin_fade_decrement(-1, 0);
    var_v1 = D_002E8320;
    if (D_002E8320 == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK *) (((s8 *) arg0) + 0x1C)) = (M2C_UNK) var_v1;
  }
}



