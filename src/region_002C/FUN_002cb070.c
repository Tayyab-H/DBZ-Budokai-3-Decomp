#include "m2c_prelude.h"

extern u8 **D_0047091C;

s32 FUN_002cb070(void)
{
  u8 *base;
  u8 *p = *D_0047091C;
  s32 i = *((s32 *) (p + 0x1760));
  s32 last = *((s32 *) (p + 0x175C));
  s32 end = *((s32 *) (p + 0x1758));
  u8 *e;
  s32 count = 0;
  base = p + 0x1360;
  while (i != end)
  {
    e = *((u8 **) ((base + (i * 0x10)) + 0x204));
    if ((e != 0) && ((*((s16 *) (e + 2))) != 8))
    {
      count++;
    }
    if (i == last)
    {
      break;
    }
    i = (i + 1) & 0x1F;
  }

  return count >= 4;
}

