#include "m2c_prelude.h"

s32 * FUN_0021c620();

void FUN_00225450(void *arg0)
{
  s32 *temp_v0;
  s32 var_v1;
  temp_v0 = FUN_0021c620(*((s32 *) (((s8 *) arg0) + 0)));
  if ((*((s32 *) (((s8 *) arg0) + 4))) == 0)
  {
    var_v1 = (*temp_v0) & 0xFFFDFFFF;
    if ((arg0 && arg0) && arg0)
    {
    }
    *temp_v0 = var_v1;
  }
  else
  {
    var_v1 = (*temp_v0) | 0x20000;
    *temp_v0 = var_v1;
  }
}

