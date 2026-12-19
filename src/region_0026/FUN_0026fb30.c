#include "m2c_prelude.h"

void FUN_0026d8a0(void);
void FUN_0026f290(void);
void FUN_0026f580(void);
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern u8 *D_004707F8;

void FUN_0026fb30(void *arg0)
{
  u8 *b;
  FUN_0026f580();
  FUN_0026f290();
  b = D_004707F8;
  if (query_render_animation_mask((*(s32 **)(*(u8 **)(b + 0x14) + 0x1C))[*(s32 *)(b + 0x40)], (f32)*(s32 *)(b + 0x48) * D_004703BC) == 0xFF)
  {
    FUN_0026d8a0();
    *(s32 *)((u8 *)arg0 + 0x1C) = 0;
  }
}
