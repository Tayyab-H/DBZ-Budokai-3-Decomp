#include "m2c_prelude.h"

extern s32 D_0046FDFC;

s32 FUN_0021c620(u32 arg0)
{
  s32 new_var;
  new_var = D_0046FDFC;
  if (arg0 == (-1))
  {
    return 0;
  }
  return (new_var + (arg0 * 0x190)) + 0x110;
}

