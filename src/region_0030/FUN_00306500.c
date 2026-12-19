#include "m2c_prelude.h"

M2C_UNK FUN_001f0820();
M2C_UNK FUN_001f0830();
f32 FUN_002b06a0();
M2C_UNK begin_fade_increment();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK cleanup_audio_routes();
M2C_UNK request_audio_resource_on_route();
M2C_UNK retire_tcb_record();
M2C_UNK retire_tcb_records_for_callback_slot();
extern u8 *D_0047097C;
extern M2C_UNK D_00492FCE[];
extern s8 D_004B4B63[];
extern void FUN_003063b0();

void FUN_00306500(u8 *arg0)
{
  M2C_UNK *var_v1;
  f32 temp_f0;
  u8 *temp_s0;
  u8 *temp_s0_2;
  temp_s0 = D_0047097C;
  temp_f0 = FUN_002b06a0();
  temp_f0 = (*((f32 *) (((s8 *) temp_s0) + 8)) = (*((f32 *) (((s8 *) temp_s0) + 8))) + temp_f0);
  if (!(temp_f0 < 90.0f))
  {
    request_audio_resource_on_route(1, 0x21050, 0);
    var_v1 = &FUN_003063b0;
    if (var_v1 == 0) var_v1 = 0;
    else var_v1 = &FUN_003063b0;
    *((M2C_UNK **) (arg0 + 0x1C)) = var_v1;
  }
  temp_s0_2 = D_0047097C;
  if (!((*((u16 *) ((temp_s0 = &(*D_00492FCE)) + ((*D_004B4B63) * 0xB8)))) & 8))
  {
    if (!((*((f32 *) (((s8 *) temp_s0_2) + 8))) < 960.0f))
    {
      goto block_7;
    }
  }
  else
  {
    block_7:
    cleanup_audio_routes(1, *D_004B4B63);

    call_sif_rpc_operation_0x14(0);
    retire_tcb_records_for_callback_slot(*((s32 *) (((s8 *) temp_s0_2) + 4)));
    begin_fade_increment(0xA, 0);
    FUN_001f0830(0xC, 0);
    FUN_001f0820();
    retire_tcb_record(*((s32 *) (((s8 *) temp_s0_2) + 0)));
    *((s32 *) (((s8 *) temp_s0_2) + 0)) = 0;
  }
}


