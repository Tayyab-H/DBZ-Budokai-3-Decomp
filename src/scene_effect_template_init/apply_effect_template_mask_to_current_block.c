#include "m2c_prelude.h"

void *memcpy_00125740(void *, void *, s32);
extern u32 D_00470924;
extern s32 D_00470928;
extern f32 D_00495700[];
extern f32 D_00495740[];
extern u8 D_00495800[];
extern u8 D_005C2100[];
extern u8 D_005C4100[];
extern f32 D_005C4118[];
extern f32 D_005C411C[];

void apply_effect_template_mask_to_current_block(void)
{
  s32 i;
  s32 off;
  u8 *p2;
  f32 *p1;
  f32 *p0;
  i = 0;
  off = 0;
  p2 = D_00495800;
  p1 = D_00495700;
  p0 = D_00495740;
  do
  {
    if ((D_00470924 >> i) & 1)
    {
      memcpy_00125740(off + (D_005C2100 + (D_00470928 << 9)), D_005C4100, 0x20);
      memcpy_00125740(p2, D_005C4100, 0x10);
      *p1 = *D_005C4118;
      *p0 = *D_005C411C;
    }
    i++;
    off += 0x20;
    p2 += 0x10;
    p1++;
    p0++;
  }
  while (i < 0x10);
}
