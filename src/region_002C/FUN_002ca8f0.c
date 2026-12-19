#include "m2c_prelude.h"

extern void *D_00470570;
extern void *D_0047091C;

s32 FUN_002ca8f0(void)
{
  s32 *new_var;
  new_var = (s32 *) (((s8 *) D_0047091C) + 0x20);
  if ((*((s8 *) (((s8 *) D_0047091C) + 0x3C))) != 0)
  {
    *((s32 *) (((s8 *) D_0047091C) + 0x20)) = 1;
  }
  if (((*new_var) != 0) && ((*((s16 *) (((s8 *) D_00470570) + 0x8944))) == 0))
  {
    return 1;
  }
  return 0;
}

