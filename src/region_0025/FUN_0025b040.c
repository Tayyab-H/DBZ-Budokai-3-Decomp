#include "m2c_prelude.h"

extern s32 D_0058D4F4[];

s32 FUN_0025b040(u8 *arg0, u8 *arg1)
{
  u8 *temp_v0;
  s32 new_var;
  s32 new_var2;
  s32 new_var3;
  u8 *temp_v0_2;
  temp_v0 = *((u8 **) (((s8 *) arg1) + 0x2C));
  new_var = *((s32 *) (((s8 *) temp_v0) + 0));
  new_var2 = *((s32 *) (((s8 *) temp_v0) + 4));
  if ((*D_0058D4F4) != 0)
  {
    new_var3 = new_var2 * 2;
    temp_v0_2 = (unsigned char *) (new_var3 + (*D_0058D4F4));
    if ((*((u16 *) (((s8 *) temp_v0_2) + 0x4C))) == 0)
    {
      *((u16 *) (((s8 *) temp_v0_2) + 0x4C)) = (u16) new_var;
    }
  }
  return 1;
}

