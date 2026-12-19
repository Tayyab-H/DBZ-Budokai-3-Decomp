#include "m2c_prelude.h"

extern void *D_0058D4F4[8];

s32 FUN_0025b080(void *arg0, void *arg1)
{
  s32 new_var;
  new_var = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  if (D_0058D4F4[0] != ((void *) 0))
  {
    *(f32 *) (((s8 *) D_0058D4F4[0]) + 0x3C) = (f32) new_var;
  }
  return 1;
}
