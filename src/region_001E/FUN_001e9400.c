#include "m2c_prelude.h"

s32 FUN_00236020();
s32 FUN_002cc120();
extern u8 *D_00470570;

s32 FUN_001e9400(void *arg0)
{
  u8 *base;
  s16 t;
  s32 r;

  base = D_00470570;
  if (*(s8 *)(base + ((s8 *)arg0)[6] * 0x2020 + 0x2828) < 2)
  {
    return -1;
  }
  t = *(s16 *)(base + 0x7E2);
  switch (t)
  {
    case 3:
      if (*(s8 *)(base + 0x8977) != 3)
      {
        return -2;
      }
      break;
    case 4:
      r = FUN_002cc120(arg0);
      if (r != -3)
      {
        return r;
      }
      break;
  }
  return FUN_00236020(arg0);
}
