#include "m2c_prelude.h"

void FUN_0028e5d0(void *arg0)
{
  s8 *new_var;
  M2C_UNK (*temp_v1)();
  s32 temp_v1_2;
  s32 var_v1;
  temp_v1 = *((M2C_UNK (**)()) (((s8 *) arg0) + 0x34));
  new_var = ((s8 *) arg0) + 0x30;
  if (temp_v1 != ((void *) 0))
  {
    temp_v1();
  }
  temp_v1_2 = (*((s32 *) new_var)) - 1;
  *((s32 *) new_var) = temp_v1_2;
  if (temp_v1_2 <= 0)
  {
    var_v1 = *((s32 *) (new_var + 0x8));
    if (var_v1 == 0)
    {
      var_v1 = 0;
    }
    *((s32 *) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}

