#include "m2c_prelude.h"

void memcpy_00125740(void *, void *, s32);
extern u32 D_00470924;
extern s32 D_00470928;
extern f32 D_00495700[];
extern f32 D_00495740[];
extern u8 D_00495800[];
extern u8 D_005C2100[];

void copy_masked_effect_rows_from_block(u8 *arg0)
{
  s32 i;
  u8 *p;
  u8 *dst;
  f32 *a;
  f32 *b;
  if (arg0 == 0)
  {
    arg0 = D_005C2100 + (D_00470928 << 9);
  }
  p = arg0;
  i = 0;
  dst = D_00495800;
  a = D_00495700;
  b = D_00495740;
  do
  {
    if ((D_00470924 >> i) & 1)
    {
      memcpy_00125740(dst, p, 0x10);
      *a = *(f32 *)(p + 0x18);
      *b = *(f32 *)(p + 0x1C);
    }
    i++;
    p += 0x20;
    dst += 0x10;
    a++;
    b++;
  }
  while (i < 0x10);
}
