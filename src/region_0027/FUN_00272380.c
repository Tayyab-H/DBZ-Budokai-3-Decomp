#include "m2c_prelude.h"

void FUN_0026d6a0(void);
void FUN_00272b70(void);
void FUN_0027a1c0(s32, s32);
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern void *D_004707FC;

void FUN_00272380(void *arg0)
{
  s32 mask = -1;
  s32 *tbl = *(s32 **)((s8 *)*(void **)((s8 *)D_004707FC + 0x20) + 0x1C);
  s32 idx = *(s32 *)((s8 *)D_004707FC + 0x74);
  f32 scale = (f32)*(s32 *)((s8 *)D_004707FC + 0x7C) * D_004703BC;
  mask &= query_render_animation_mask(tbl[idx], scale);
  if (mask == 0xFF)
  {
    s8 *g = D_004707FC;
    switch (*(s32 *)(g + 0x40))
    {
      case 0:
        FUN_0026d6a0();
        *(s32 *)((s8 *)arg0 + 0x1C) = 0;
        break;
      case 1:
        FUN_0027a1c0(*(s32 *)(g + 0x4C), *(s32 *)(g + 0x48));
        FUN_00272b70();
        break;
    }
  }
}
