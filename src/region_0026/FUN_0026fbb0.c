#include "m2c_prelude.h"

void FUN_0026f290(void);
void FUN_0026f580(void);
s32 query_render_animation_mask(s32 a, f32 b);
extern f32 D_004703BC;
typedef struct { u8 pad[0x1C]; s32 *tbl; } Sub;
typedef struct { u8 pad[0x14]; Sub *sub; u8 pad2[0x40 - 0x18]; s32 idx; u8 pad3[4]; s32 x48; } Obj;
extern Obj *D_004707F8;
extern void FUN_0026f740();

void FUN_0026fbb0(void *arg0)
{
  Obj *o;
  FUN_0026f580();
  FUN_0026f290();
  o = D_004707F8;
  if (query_render_animation_mask(o->sub->tbl[o->idx], (f32)o->x48 * D_004703BC) == 0xFF)
  {
    void *f = (void *)FUN_0026f740;
    if (!f) f = 0;
    *(void **)((u8 *)arg0 + 0x1C) = f;
  }
}
