#include "m2c_prelude.h"

s32 query_render_animation_mask(s32 a, f32 b);
void retire_tcb_record(s32);
extern void FUN_002b3d40();
extern f32 D_004703BC;
extern u8 *D_00470900;

void FUN_002b3c40(u8 *arg0)
{
  s32 *p30 = (s32 *)(arg0 + 0x30);
  u8 *t = D_00470900 + *p30 * 0x1C8;
  u8 *s0 = t + 0x48;
  s32 *v;
  s32 i;
  void *fp;
  if (query_render_animation_mask((*(s32 **)(*(u8 **)(D_00470900 + 0x10) + 0x1C))[*(s32 *)(t + 0x120)], (f32)*(s32 *)(t + 0x128) * D_004703BC) == 0xFF)
  {
    *(s32 *)(s0 + 0xC) = 9;
    if (*(s32 *)(s0 + 0x14) != 0)
    {
      fp = FUN_002b3d40;
      *(void **)(arg0 + 0x1C) = fp == 0 ? 0 : fp;
      return;
    }
    i = 0;
    v = (s32 *)(D_00470900 + *p30 * 8 + 0x18);
    do
    {
      retire_tcb_record(*v);
      i++;
      *v = 0;
      v++;
    } while (i < 2);
  }
}
