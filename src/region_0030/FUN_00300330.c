#include "m2c_prelude.h"

s32 query_render_animation_mask(s32, f32);
void retire_tcb_record(s32);
extern f32 D_004703BC;
extern u8 *D_00470974;

void FUN_00300330(s32 arg0)
{
  u8 *render;
  s32 mask;
  u8 *base;
  s32 *cnt;
  mask = -1;
  base = D_00470974;
  render = *(u8 **)(base + 0x30);
  cnt = (s32 *)(base + 0x10C);
  mask &= query_render_animation_mask(*(s32 *)(*(u8 **)(render + 0x1C) + 0x6C), (f32)*(s32 *)(base + 0x114) * D_004703BC);
  mask &= query_render_animation_mask(*(s32 *)(*(u8 **)(render + 0x1C) + 0x18), (f32)cnt[2] * D_004703BC);
  mask &= query_render_animation_mask(*(s32 *)(*(u8 **)(render + 0x1C) + 0x84), (f32)cnt[2] * D_004703BC);
  if (mask == 0xFF)
  {
    retire_tcb_record(arg0);
  }
  cnt[2] = cnt[2] + 1;
}
