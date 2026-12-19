#include "m2c_prelude.h"

static inline s16 *get_q(u8 *base, s32 idx)
{
  return *(s16 **)(base + idx * 16 + 0x204);
}

s32 is_selected_character_pair_value_below_bounds(u8 *arg0)
{
  u8 *p = *(u8 **)(arg0 + 0x1354);
  u8 *b = p + 0x1360;
  s16 *q = ((s16 **)(b + 0x204))[*(s32 *)(b + 0x3FC) * 4];
  f32 v;
  s32 i;
  s32 ok;
  if (q[1] != 5)
    return 0;
  switch (q[0])
  {
    case 1: v = *(f32 *)(arg0 + 0x1780); break;
    case 2: v = *(f32 *)(arg0 + 0x1784); break;
    default: v = *(f32 *)(arg0 + 0x1788); break;
  }
  for (i = 0; i < 3; i++, arg0 += 4)
  {
    ok = v > *(f32 *)(arg0 + 0x1780);
    if ((ok ^ 1) == 0)
      return 0;
  }
  return v < 10.0f;
}
