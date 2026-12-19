#include "m2c_prelude.h"

s32 FUN_001439c0(s32 *p);
extern u8 D_005BC560[];

s32 FUN_002abe50(s32 **arg0, u8 *arg1)
{
  s32 buf[5];
  s32 idx = **(s32 **)(arg1 + 0x2C);
  u8 *e = D_005BC560 + **arg0 * 0x240 + idx * 0x24;
  s32 *a = (s32 *)(e + 0xC);
  s32 *b = (s32 *)(e + 0x18);
  if (a[1] != 0 && b[1] != 0)
  {
    buf[0] = idx;
    buf[1] = a[2];
    buf[2] = b[2];
    buf[3] = a[1];
    buf[4] = b[1];
    if (FUN_001439c0(buf) != 0)
    {
      arg0[4] = (s32 *)FUN_002abe50;
      return 3;
    }
  }
  arg0[4] = 0;
  return 1;
}
