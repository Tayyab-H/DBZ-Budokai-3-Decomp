#include "m2c_prelude.h"

s32 passes_character_animation_descriptor_gate(u8 *arg0)
{
  u8 *b = arg0 + 0x1360;
  s16 *e;
  s32 v;
  s16 *t = (s16 *)(b + 0x64);
  s32 neg = !(*(s32 *)(arg0 + 0x1CF0) >= 0);
  if (*(s32 *)(arg0 + 0x13A8) >= 0)
    return 0;
  if (*(s32 *)(b + 0x4C) >= 0)
    return 0;
  if (neg && *(s32 *)(b + 0x54) >= 0)
    return 0;
  v = *(s32 *)(b + 0x50);
  if (v == 0)
    return 0;
  if (v < -5)
    return 0;
  if (v > 10)
    return 0;
  e = t + *(s32 *)(b + 0x58) * 2;
  if (e[0] != 1)
    return 0;
  v = e[1];
  if (v < 0)
    v = -v;
  if (v > 15)
    return 0;
  return 1;
}
