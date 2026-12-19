#include "m2c_prelude.h"

extern u8 *D_00470570;

void FUN_001d8b50(u8 *arg0)
{
  u8 *base = D_00470570;
  s32 i;
  u8 *p;
  if (*(s32 *)(base + 0x88F8) == 4)
  {
    i = 0;
    if (i < *(s32 *)(base + 0x88D8))
    {
      p = base;
      do
      {
        if (*(s8 *)(p + 0x2828) != -1)
          *(s8 *)(p + 0x2828) = 2;
        i++;
        p += 0x2020;
      } while (i < *(s32 *)(base + 0x88D8));
    }
  }
  *(s8 *)(arg0 + 0x183F) = -1;
  *(s32 *)(arg0 + 0x1840) = 0;
}
