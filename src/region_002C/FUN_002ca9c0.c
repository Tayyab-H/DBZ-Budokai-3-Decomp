#include "m2c_prelude.h"

extern void *D_0047091C;

s32 FUN_002ca9c0(void)
{
  s8 *new_var;
  void *temp_a1;
  void *new_var2;
  new_var2 = D_0047091C;
  new_var = ((s8 *) new_var2) + 0x20;
  temp_a1 = *((void **) (((s8 *) new_var2) + 0));
  if ((*((s16 *) (((s8 *) temp_a1) + 0xCAE))) == 0x32)
  {
    *((s8 *) (((s8 *) new_var2) + 0x30)) = (s8) (*((s32 *) (((s8 *) temp_a1) + 0xBA4)));
  }
  if ((*((s8 *) (((s8 *) new_var2) + 0x3A))) != 0)
  {
    *((s32 *) new_var) = 1;
  }
  if (((*((s32 *) new_var)) != 0) && ((*((s16 *) (((s8 *) new_var2) + 0x32))) != (-1)))
  {
    return 1;
  }
  return 0;
}
