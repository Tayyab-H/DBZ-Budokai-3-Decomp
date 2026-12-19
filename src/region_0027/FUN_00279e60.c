#include "m2c_prelude.h"

u32 FUN_0026d510();
M2C_UNK FUN_0026d530();
M2C_UNK FUN_00277310();
s32 query_render_animation_mask(s32, f32);
M2C_UNK request_audio_resource_on_route();
void set_audio_route_gain(s32, f32);
M2C_UNK set_audio_route_state();
extern M2C_UNK D_002794D0[];
extern s32 D_00453270[];
extern f32 D_004703BC;
extern u8 *D_0047080C;
extern f32 D_004E0618[];

void FUN_00279e60(u8 *arg0)
{
  s32 *new_var;
  s32 temp_s0;
  u8 *temp_s0_2;
  u8 *temp_s0_3;
  M2C_UNK *var_v1;
  char new_var2;
  new_var = (s32 *) (arg0 + 0x30);
  temp_s0 = -1;
  temp_s0 &= query_render_animation_mask(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) (*((u8 **) (((s8 *) D_0047080C) + 0x28)))) + 0x1C)))) + 4)), ((f32) (*((s32 *) (D_0047080C + 0xA0)))) * D_004703BC);
  *((s32 *) (D_0047080C + 0xA0)) += 1;
  *((s32 *) (D_0047080C + 0x100)) += 1;
  *((s32 *) (D_0047080C + 0x130)) += 1;
  *((s32 *) (D_0047080C + 0x190)) += 1;
  new_var2 = 0;
  *((s32 *) (D_0047080C + 0xD0)) += 1;
  FUN_00277310();
  if (temp_s0 == 0xFF)
  {
    temp_s0_2 = D_0047080C + 0xC8;
    *((s32 *) (temp_s0_2 + 0x10)) = (s32) (FUN_0026d510() & 0xFF);
    temp_s0_3 = D_0047080C + 0xC8;
    *((s32 *) (temp_s0_3 + 0x10)) = ((s32) (FUN_0026d510() & 0xFF)) + new_var2;
    FUN_0026d530(2, 0);
    temp_s0 = D_00453270[FUN_0026d510() & 0xFF];
    set_audio_route_gain(1, D_004E0618[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, temp_s0 | 0x20000, 0);
    *new_var = 0x3C;
    var_v1 = D_002794D0;
    if (D_002794D0 == 0)
    {
      var_v1 = (void *) 0;
    }
    else
    {
      var_v1 = D_002794D0;
    }
    *((M2C_UNK **) (arg0 + 0x1C)) = var_v1;
  }
}

