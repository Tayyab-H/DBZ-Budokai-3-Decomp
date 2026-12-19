#include "m2c_prelude.h"

extern void *D_00470570;

int FUN_001cb7a0(void)
{
  u8 *new_var;
  new_var = D_00470570;
  *((s8 *) (new_var + 0x8AB2)) = 1;
  *((s8 *) (new_var + 0x8AB3)) = -1;
  *((s32 *) (new_var + 0x891C)) = 0;
  return 1;
}
