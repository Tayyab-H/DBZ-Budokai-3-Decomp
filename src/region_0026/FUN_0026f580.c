#include "m2c_prelude.h"

s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern u8 *D_004707F8;

void FUN_0026f580(void)
{
  s32 *s0;
  *(s32 *)(D_004707F8 + 0x48) += 1;
  *(s32 *)(D_004707F8 + 0x78) += 1;
  s0 = (s32 *)(D_004707F8 + 0xA0);
  if (*(s32 *)(D_004707F8 + 0xAC) == 0)
  {
    s0[2] += 1;
    if (query_render_animation_mask(*(s32 *)(*(s32 *)(*(u8 **)(D_004707F8 + 0x14) + 0x1C) + s0[0] * 4), (f32)s0[2] * D_004703BC) == 0xFF)
    {
      s0[3] = -1;
      *(s32 *)(D_004707F8 + 0x34) = *(s32 *)(D_004707F8 + 0x30);
    }
  }
  *(s32 *)(D_004707F8 + 0xD8) += 1;
  *(s32 *)(D_004707F8 + 0x108) += 1;
  *(s32 *)(D_004707F8 + 0x138) += 1;
  *(s32 *)(D_004707F8 + 0x168) += 1;
}
