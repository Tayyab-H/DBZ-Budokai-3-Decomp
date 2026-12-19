#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
void FUN_00143f20(s32, s32, f32);
M2C_UNK FUN_002c0490();
M2C_UNK FUN_002e4d60();
M2C_UNK FUN_002e5040();
s32 get_audio_route_state();
s32 request_audio_resource_on_route();
void set_audio_route_gain(s32, f32);
M2C_UNK set_audio_route_state();
extern f32 D_004703BC;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern f32 D_004E0614[];
extern f32 D_004E0618[];
extern void FUN_002e5840();

void FUN_002e5980(u8 *arg0)
{
  M2C_UNK *var_v1;
  s8 *new_var;
  f32 temp_f0;
  f32 temp_f2;
  s8 *new_var3;
  s8 *new_var2;
  u16 var_s0;
  u8 temp_v1;
  u8 *temp_s1;
  temp_s1 = *((u8 **) (((s8 *) arg0) + 0x30));
  var_s0 = 0;
  new_var2 = (new_var3 = (s8 *) temp_s1);
  FUN_002e4d60(temp_s1);
  temp_f2 = *((f32 *) (new_var3 + 0x10C));
  if (!(temp_f2 <= 0.0f))
  {
    temp_f0 = temp_f2 - D_004703BC;
    *((f32 *) (new_var3 + 0x10C)) = temp_f0;
    if (temp_f0 <= 0.0f)
    {
      *((s32 *) (new_var3 + 0x110)) = request_audio_resource_on_route(1, 0x210A2, 0);
      set_audio_route_gain(*((s32 *) (new_var2 + 0x110)), *D_004E0618);
      set_audio_route_state(*((s32 *) (new_var2 + 0x110)), 0);
      FUN_002c0490(*((s32 *) (new_var2 + 8)), 0x14);
    }
    return;
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
  new_var = new_var2;
  var_s0 = var_s0;
  temp_v1 = *((u8 *) (new_var + 0xCD));
  if (temp_v1 & 1)
  {
    var_s0 |= *D_00492FCE;
  }
  if (temp_v1 & 2)
  {
    var_s0 |= *D_00493086;
  }
  if ((get_audio_route_state(*((s32 *) (new_var + 0x110))) == 5) || (var_s0 & 0x5000))
  {
    FUN_00143f20(1, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(1, 0, 0xD, 0);
    }
    *((f32 *) (new_var + 0x10C)) = 145.0f;
    *((s8 *) (new_var + 0xF4)) = 5;
    FUN_002c0490(*((s32 *) (new_var + 8)), -1);
    FUN_002e5040(temp_s1);
    var_v1 = &FUN_002e5840;
    if ((&FUN_002e5840) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}






