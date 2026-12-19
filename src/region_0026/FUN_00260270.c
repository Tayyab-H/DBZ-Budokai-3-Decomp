#include "m2c_prelude.h"

M2C_UNK FUN_0020a4d0();
s32 FUN_0020a5f0();
void * FUN_0020a720();
extern void FUN_00260210();

s32 FUN_00260270(void *arg0, void *arg1)
{
  f32 temp_f0;
  s32 new_var2;
  s32 temp_s1;
  s32 temp_s2;
  void *temp_v0;
  s8 *new_var;
  void *temp_v0_2;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var2 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_s2 = new_var2;
  temp_s1 = *((s32 *) (((s8 *) temp_v0) + 0));
  temp_v0_2 = FUN_0020a720(temp_s2);
  *((s8 *) (((s8 *) arg0) + 0x28)) = (s8) temp_s2;
  temp_f0 = (f32) temp_s1;
  *((f32 *) (((s8 *) temp_v0_2) + 0xE0)) = temp_f0;
  new_var = (s8 *) arg0;
  *((f32 *) (((s8 *) temp_v0_2) + 0xE4)) = temp_f0;
  *((M2C_UNK **) (new_var + 0x10)) = (M2C_UNK *) (&FUN_00260210);
  if (((*((s32 *) (((s8 *) (*((void **) (new_var + 0)))) + 0xC))) != 3) && (FUN_0020a5f0(*((s8 *) (new_var + 0x28))) != 0))
  {
    *((M2C_UNK **) (new_var + 0x10)) = (void *) 0;
    return 1;
  }
  FUN_0020a4d0(*((s8 *) (new_var + 0x28)));
  return 3;
}


