#include "m2c_prelude.h"

void FUN_00269b90(void);
void FUN_00269cc0(void);
void FUN_00276a40(void);
u32 advance_pseudorandom_state(s32);
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern void FUN_0026a650(void);

void FUN_0026b010(void *arg0)
{
  s32 *s;
  u8 *p;
  FUN_00269b90();
  FUN_00269cc0();
  p = D_004707E0;
  s = (s32 *)(p + 0x120);
  if (query_render_animation_mask((*(s32 **)(*(u8 **)(p + 0x24) + 0x1C))[*s],
        (f32)*(s32 *)(p + 0x128) * D_004703BC) == 0xFF)
  {
    D_004707E0[0x5D] = (advance_pseudorandom_state(0x20) % 3U) == 0;
    s[0] = (D_004707E0[0x5D] & 1) ? 0x10 : 0x14;
    s[2] = 0;
    s[4] = 1;
    FUN_00276a40();
    {
      void *f = (void *)FUN_0026a650;
      if (!f) f = 0;
      *(void **)((u8 *)arg0 + 0x1C) = f;
    }
  }
}
