#include "m2c_prelude.h"

void *memcpy_00125740(void *dst, void *src, u32 n);
extern u8 D_00456B20[];
extern void *D_00470934;
extern u8 D_004B4B40[];

void FUN_002df3d0(void)
{
  void *g = D_00470934;
  s32 i;
  for (i = 0; i < 2; i++)
  {
    s8 *d = (s8 *)(D_004B4B40 + 0x2BA86 + i * 10);
    s8 *s = (s8 *)(D_004B4B40 + 0x2BAA2 + i * 10);
    s8 c;
    d[0] = s[0];
    d[1] = s[1];
    c = d[0];
    if (c == 0 || c == 1)
    {
      memcpy_00125740(d + 2, D_00456B20 + c * 8, 8);
    }
    else
    {
      d[2] = s[2];
      d[3] = s[3];
      d[4] = s[4];
      d[5] = s[5];
      d[6] = s[6];
      d[7] = s[7];
      d[8] = s[8];
      d[9] = s[9];
    }
  }
  *(s32 *)((s8 *)g + 0x330) = 0;
  *(s32 *)((s8 *)g + 0x334) = 0;
  *(s32 *)((s8 *)g + 0x338) = 0;
  *(s32 *)((s8 *)g + 0x32C) = 0x42700000;
}
