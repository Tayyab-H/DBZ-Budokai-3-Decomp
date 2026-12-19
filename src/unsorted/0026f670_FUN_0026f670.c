#include "m2c_prelude.h"

void FUN_0026f740(void);
void FUN_0026f580(void);
void FUN_0026f290(void);
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern void *D_004707F8;

typedef struct RenderOwner {
    u8 pad[0x1C];
    s32 *render;
} RenderOwner;

void FUN_0026f670(void *arg0)
{
  s32 mask;
  void (*callback)(void);
  RenderOwner *owner;
  FUN_0026f580();
  FUN_0026f290();
  mask = -1;
  owner = *((RenderOwner **) (((s8 *) D_004707F8) + 0x14));
  mask &= query_render_animation_mask(owner->render[*((s32 *) (((s8 *) D_004707F8) + 0x70))], ((f32) (*((s32 *) (((s8 *) D_004707F8) + 0x78)))) * D_004703BC);
  mask &= query_render_animation_mask(owner->render[*((s32 *) (((s8 *) D_004707F8) + 0xa0))], ((f32) (*((s32 *) (((s8 *) D_004707F8) + 0xa8)))) * D_004703BC);
  if (mask == 0xFF)
  {
    callback = FUN_0026f740;
    *(void (**)(void))((u8 *)arg0 + 0x1C) = callback == 0 ? 0 : callback;
  }
}

