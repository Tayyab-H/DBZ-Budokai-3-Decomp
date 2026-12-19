#include "m2c_prelude.h"

void create_bg_cross_fade_tcb(s32, s32, s32, f32, f32);

s32 FUN_00253140(u8 **arg0, u8 *arg1)
{
  u8 *v1 = *arg0;
  u8 *v0 = *(u8 **)(arg1 + 0x2C);
  create_bg_cross_fade_tcb(*(s32 *)(v0 + 8), *(s32 *)(v1 + 0x18), *(s32 *)(v1 + 0x14), (f32)*(s32 *)(v0 + 4), (f32)*(s32 *)(v0 + 0));
  return 1;
}
