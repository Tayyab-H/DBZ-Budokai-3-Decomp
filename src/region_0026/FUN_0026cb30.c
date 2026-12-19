#include "m2c_prelude.h"

M2C_UNK FUN_0026b770();
M2C_UNK FUN_0026b880();
M2C_UNK FUN_0027a260();
u32 advance_pseudorandom_state(s32);
s32 query_render_animation_mask(s32 arg0, f32 arg1);
extern M2C_UNK D_00452EB0[];
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern M2C_UNK *D_004707F0;
extern void FUN_0026bd20();

void FUN_0026cb30(u8 *arg0)
{
  s32 *s1;
  s32 *s0;
  u8 *p;
  void *fp;
  s1 = (s32 *)(arg0 + 0x30);
  FUN_0026b770();
  FUN_0026b880();
  p = D_004707E0;
  s0 = (s32 *)(p + 0x120);
  if (query_render_animation_mask((*(s32 **)(*(u8 **)(p + 0x24) + 0x1C))[*s0], (f32)*(s32 *)(p + 0x128) * D_004703BC) == 0xFF)
  {
    D_004707F0 = D_00452EB0;
    D_004707E0[0x5D] = (advance_pseudorandom_state(0x20) % 3U) == 0;
    s0[0] = (D_004707E0[0x5D] & 1) ? 0x10 : 0x14;
    s0[2] = 0;
    s0[4] = 1;
    *s1 = 0;
    FUN_0027a260();
    fp = FUN_0026bd20;
    if (fp == 0)
      fp = 0;
    *(void **)(arg0 + 0x1C) = fp;
  }
}
