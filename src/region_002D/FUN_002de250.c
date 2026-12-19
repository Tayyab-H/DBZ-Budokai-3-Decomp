#include "m2c_prelude.h"

extern s8 D_004703F4;
extern void *D_00470934;
extern void FUN_002ddf00();

void FUN_002de250(void)
{
  f32 temp_f1;
  f32 var_f2;
  s8 *new_var2;
  void *new_var;
  new_var = D_00470934;
  if (D_004703F4 != 3)
  {
    var_f2 = 1.0f;
  }
  else
  {
    var_f2 = 1.2f;
  }
  temp_f1 = (*((f32 *) (((s8 *) new_var) + 0x39C))) + var_f2;
  *((f32 *) (((s8 *) new_var) + 0x39C)) = (*((f32 *) (((s8 *) new_var) + 0x39C))) + var_f2;
  if (!(temp_f1 < 75.0f))
  {
    new_var2 = (s8 *) new_var;
    *((s32 *) (new_var2 + 0x39C)) = 0;
    *((M2C_UNK **) (new_var2 + 0x344)) = &FUN_002ddf00;
  }
}


