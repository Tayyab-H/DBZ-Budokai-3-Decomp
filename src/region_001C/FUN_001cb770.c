#include "m2c_prelude.h"

extern void *D_00470570;

s32 FUN_001cb770(void)
{
  s8 *new_var;
  new_var = (s8 *) D_00470570;
  *((s8 *) (new_var + 0x8AB2)) = 0;
  *((s8 *) (new_var + 0x8AB3)) = -1;
  return 1;
}

