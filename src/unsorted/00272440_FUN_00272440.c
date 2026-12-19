#include "m2c_prelude.h"

typedef void (*TcbCallback)(void *);
void FUN_00271af0(void *);
s32 query_render_animation_mask(void *, f32);
extern f32 D_004703BC;
extern void *D_004707FC;
typedef struct RenderOwner { u8 pad[0x1C]; void **render; } RenderOwner;
void FUN_00272440(void *arg0)
{
  s32 *timer = (s32 *) (((u8 *) arg0) + 0x30);
  RenderOwner *owner;
  s32 mask;
  TcbCallback callback;
  mask = -1;
  owner = *((RenderOwner **) (((s8 *) D_004707FC) + 0x20));
  mask &= query_render_animation_mask(owner->render[*((s32 *) (((s8 *) D_004707FC) + 0x74))], ((f32) (*((s32 *) (((s8 *) D_004707FC) + 0x7C)))) * D_004703BC);
  mask &= query_render_animation_mask(owner->render[*((s32 *) (((s8 *) D_004707FC) + 0x104))], ((f32) (*((s32 *) (((s8 *) D_004707FC) + 0x10C)))) * D_004703BC);
  if (mask == 0xFF)
  {
    *timer = 60;
    *((TcbCallback *) (((s8 *) arg0) + 0x1C)) = FUN_00271af0 == 0 ? (TcbCallback)0 : FUN_00271af0;
  }
}


