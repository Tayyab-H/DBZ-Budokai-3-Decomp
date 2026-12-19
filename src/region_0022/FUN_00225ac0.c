#include "m2c_prelude.h"

s32 *FUN_0021c620(s32);
void FUN_0023f7a0(s32);
extern u8 *D_0046FDFC;
extern u8 *D_00470570;

void FUN_00225ac0(s32 *arg0)
{
  u8 *s2 = D_0046FDFC;
  s32 *p;
  s32 *q;
  s32 i;
  s32 m;

  p = FUN_0021c620(arg0[0]);
  for (i = 0; i < *(s32 *)(D_00470570 + 0x88D8); i++)
  {
    q = FUN_0021c620(i);
    *q &= 0x31C900;
    *q |= 0xA;
  }
  if (*(s16 *)(s2 + 0xDF0) == 2 && arg0[1] == 3)
    m = 2;
  else
    m = arg0[1];
  switch (m)
  {
    case 0:
      *p |= 0x4000;
      break;
    case 2:
      *p |= 0x8000;
      break;
    case 3:
      *p |= 0x10000;
      break;
    default:
      *p &= 0x31C900;
      *p |= 0xA;
      return;
  }
  FUN_0023f7a0(arg0[0]);
}
