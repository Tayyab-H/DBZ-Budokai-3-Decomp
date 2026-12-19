#include "m2c_prelude.h"

extern void *D_00470570;

s32 FUN_001b07c0(void)
{
  s8 *new_var;
  if (D_00470570 == ((void *) 0))
  {
    return 0;
  }
  new_var = (s8 *) D_00470570;
  *((s32 *) (new_var + 0x8914)) = 0;
  *((s8 *) (new_var + 0x8AAD)) = 1;
  *((s8 *) (new_var + 0x8AAE)) = 0;
  return 0;
}

