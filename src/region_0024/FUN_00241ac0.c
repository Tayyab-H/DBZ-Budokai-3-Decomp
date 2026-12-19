#include "m2c_prelude.h"
M2C_UNK FUN_00243280();
extern s32 D_0046FE44;
extern s8 D_004703F4;
extern u8 *D_00470570;
void FUN_00241ac0(s32 arg0)
{
  f32 var_f2;
  float new_var5;
  s8 *new_var7;
  char new_var3;
  f32 *new_var2;
  f32 var_f2_2;
  f32 *new_var[2];
  float new_var6;
  u8 *new_var4;
  f32 new_var8;
  u8 *temp_a3;
  u8 *temp_v0;
  temp_a3 = (D_00470570 + (arg0 * 0x2020)) + 0x830;
  new_var[1] = (unsigned char *) (D_0046FE44 + (arg0 << 7));
  if ((*((s32 *) (((s8 *) new_var[1]) + 0x2C))) & 0x80)
  {
    temp_v0 = *((u8 **) (((s8 *) temp_a3) + 0x1354));
    new_var5 = 0.0f;
    var_f2 = (*((f32 *)(temp_v0 + 0x1A40)) > 0.0f) ? ((f32 *)(temp_v0 + 0x17D0))[1] : *((f32 *)(temp_v0 + 0x17D0));
    new_var6 = *((f32 *) (((s8 *) temp_v0) + 0x17D4));
  }
  else
  {
    new_var7 = (s8 *) temp_a3;
    new_var5 = 0.0f;
    var_f2 = (*((f32 *)(temp_a3 + 0x1A40)) > 0.0f) ? ((f32 *)(temp_a3 + 0x17D0))[1] : *((f32 *)(temp_a3 + 0x17D0));
    new_var6 = *((f32 *) (new_var7 + 0x17D4));
    var_f2 = var_f2;
  }
  temp_a3--;
  new_var3 = 0x2020;
  new_var4 = (s8 *) new_var[1];
  if ((*((f32 *) (((s8 *) (temp_a3 + 0x1)) + 0x17C0))) <= new_var5)
  {
    if (D_00470570 != ((void *) 0))
    {
      temp_a3 = D_00470570;
      var_f2_2 = *((f32 *) (((s8 *) temp_a3) + 0x88F0));
    }
    else
    {
      temp_a3++;
      var_f2_2 = D_004703F4 != 3 ? 1.0f : 1.2f;
    }
    temp_a3 = new_var4;
    new_var4 = temp_a3 + 0x24;
    *((f32 *) new_var4) = (f32) ((*((f32 *) new_var4)) - (0.005f * var_f2_2));
  }
  else
  {
    *((f32 *) (((s8 *) new_var[1]) + 0x24)) = (f32) (var_f2 / new_var6);
  }
  temp_a3 = (s8 *) new_var[1];
  if (!((*((f32 *) (temp_a3 + 0x24))) <= 1.0f))
  {
    *((f32 *) (temp_a3 + 0x24)) = 1.0f;
  }
  if ((*((f32 *) (temp_a3 + 0x24))) <= new_var5)
  {
    *((f32 *) (temp_a3 + 0x24)) = new_var5;
  }
  FUN_00243280(arg0);
}


