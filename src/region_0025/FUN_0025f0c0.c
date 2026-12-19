#include "m2c_prelude.h"

s32 FUN_0020ee10();
M2C_UNK FUN_0020f1d0(s8 arg0, f32 arg1);
M2C_UNK FUN_0020f290();
extern void FUN_0025f050();

s8 FUN_0025f0c0(void *arg0, void *arg1)
{
  s8 *new_var;
  s32 temp_a2;
  s32 temp_v0;
  s32 new_var2;
  void *temp_v1;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_v0 = *((s32 *) (((s8 *) temp_v1) + 4));
  temp_a2 = *((s32 *) (((s8 *) temp_v1) + 0));
  new_var2 = *((s32 *) (((s8 *) temp_v1) + 8));
  *((s8 *) (((s8 *) arg0) + 0x2A)) = (s8) new_var2;
  *((s8 *) (((s8 *) arg0) + 0x2B)) = (s8) temp_a2;
  *((void **) (((s8 *) arg0) + 0x10)) = (void *) FUN_0025f050;
  FUN_0020f290(*((s8 *) (((s8 *) arg0) + 0x2A)), temp_v0, temp_a2);
  new_var = (s8 *) arg0;
  FUN_0020f1d0(*((s8 *) (new_var + 0x2A)), 0.0f);
  if (FUN_0020ee10(*((s8 *) (new_var + 0x2A)), 1) != 0)
  {
    temp_v0 = *((s8 *) (new_var + 0x2B));
    if (temp_v0 > 0)
    {
      *((s8 *) (new_var + 0x2B)) = (s8) (temp_v0 - 1);
      if ((*((s8 *) (new_var + 0x2B))) == 0)
      {
        *((M2C_UNK **) (new_var + 0x10)) = (void *) 0;
        return 1;
      }
    }
  }
  return 3;
}




