#include "m2c_prelude.h"

extern void *D_004708CC;

void FUN_002a0d50(s32 arg0)
{
  void *new_var;
  new_var = D_004708CC;
  if (arg0 == 0)
  {
    *((s32 *) (((s8 *) D_004708CC) + 0x40)) = arg0;
    return;
  }
  *((s32 *) (((s8 *) new_var) + 0x40)) = -1;
}

