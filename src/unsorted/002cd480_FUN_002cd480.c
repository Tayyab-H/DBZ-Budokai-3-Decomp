#include "m2c_prelude.h"

s32 * FUN_0021c620();
s32 FUN_0021c660();
M2C_UNK FUN_002cc840();
M2C_UNK FUN_002ccb70();
M2C_UNK advance_render_animation_node(s32, f32);
s32 find_character_animation_scale_key_index();
M2C_UNK set_resource_translation_context();
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_00470710;
extern s32 D_00470920;
extern void FUN_002cd2d0();

void FUN_002cd480(u8 *arg0)
{
  s32 temp_a0;
  s32 new_var3[2];
  s32 var_v1;
  int new_var2;
  u8 *new_var4[2];
  u8 *temp_s4;
  s8 *new_var;
  temp_s4 = D_0046FDFC;
  if (D_00470570 != ((void *) 0))
  {
    var_v1 = *((s32 *) (((s8 *) D_00470570) + 0x88EC));
  }
  else
  {
    var_v1 = 0;
  }
  new_var = &FUN_002cd2d0;
  if (var_v1 == 0)
  {
    new_var4[0] = arg0 + 0x30;
    new_var = arg0;
    new_var = new_var + 0x30;
    new_var4[1] = (unsigned char *) ((*((s32 *) (((s8 *) arg0) + 0x30))) + 0x30);
    new_var3[0] = FUN_0021c660(*((s32 *) (((s8 *) arg0) + 0x3C)));
    new_var3[1] = find_character_animation_scale_key_index(*((s32 *) ((new_var = (s8 *) new_var4[0]) + 0xC)));
    *((f32 *) (((s8 *) new_var) + 8)) = (f32) ((*((f32 *) (((s8 *) new_var) + 8))) + D_00470710);
    temp_s4 = (s8 *) temp_s4;
    if ((*FUN_0021c620(*((s32 *) (((s8 *) new_var4[0]) + 0xC)))) & 0x80)
    {
      if (D_00470920 == 0)
      {
        FUN_002ccb70(new_var4[1], new_var3[0], new_var3[1], 0);
        D_00470920 = 1;
      }
    }
    else
    {
      D_00470920 = 0;
    }
    FUN_002cc840(new_var4[1], new_var3[0], 0);
    new_var2 = *((s32 *) (temp_s4 + 0xE84));
    temp_a0 = new_var2;
    D_00470704 = temp_a0;
    D_0047070C = 0x04010000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04010000);
    D_00470238 = 0;
    advance_render_animation_node(*((s32 *) (new_var4[1] + 0x14)), 1.0f);
    if (!((*((f32 *) (((s8 *) new_var4[0]) + 8))) < 30.0f))
    {
      FUN_002ccb70(new_var4[1], new_var3[0], new_var3[1], 2);
      {
        void (*callback)() = FUN_002cd2d0;
        *((void (**)())(arg0 + 0x1C)) = (callback == 0) ? 0 : callback;
      }
    }
  }
}








