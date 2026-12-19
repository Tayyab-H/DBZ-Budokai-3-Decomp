#include "m2c_prelude.h"

M2C_UNK FUN_001e2630();
M2C_UNK FUN_00208f70();
extern s8 D_004703F4;
extern u8 *D_00470570;

s32 FUN_0024a760(u8 *arg0)
{
  f32 temp_f1;
  f32 var_f2;
  f32 var_f2_2;
  s32 new_var3;
  s8 *new_var;
  u8 *temp_a0;
  u8 *temp_a1;
  s32 *new_var2;
  new_var = (s8 *) arg0;
  temp_a1 = *((u8 **) (new_var + 0xC));
  new_var2 = (s32 *) (new_var + 8);
  new_var3 = *new_var2;
  if (D_00470570 != ((void *) 0))
  {
    var_f2 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
  }
  else
  {
    var_f2 = (D_004703F4 != 3) ? 1.0f : 1.2f;
  }
  *((f32 *) (new_var + 0x4C)) = (f32) ((*((f32 *) (new_var + 0x4C))) + ((*((f32 *) (((s8 *) temp_a1) + 0xD0))) * var_f2));
  if (D_00470570 != ((void *) 0))
  {
    var_f2_2 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
  }
  else
  {
    var_f2_2 = (D_004703F4 != 3) ? 1.0f : 1.2f;
  }
  *((f32 *) (new_var + 0x50)) += var_f2_2;
  temp_f1 = *((f32 *) (new_var + 0x50));
  if ((!(temp_f1 <= 32.0f)) && ((*((s16 *) (new_var + 4))) & 0x800))
  {
    FUN_001e2630(new_var3, temp_a1);
    *((s16 *) (new_var + 4)) = (s16) ((*((s16 *) (new_var + 4))) & (~0x800));
  }
  temp_a0 = *((u8 **) (new_var + 0x44));
  if (temp_a0 != ((void *) 0))
  {
    FUN_00208f70(temp_a0);
    if ((*((s32 *) (((s8 *) (*((u8 **) (new_var + 0x44)))) + 0x38))) < 0)
    {
      *((u8 **) (new_var + 0x44)) = (void *) 0;
      return 1;
    }
  }
  return 0;
}


