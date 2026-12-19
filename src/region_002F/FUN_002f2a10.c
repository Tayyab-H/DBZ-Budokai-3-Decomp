#include "m2c_prelude.h"

void *acquire_render_record_buffer(s32, float);
void memset_001258f8(void *, s32, s32);
extern void *D_0047096C;

void FUN_002f2a10(void *arg0)
{
  struct 
  {
    s32 pad[4];
    s32 x;
  } *t;
  s32 i;
  void *r;
  void **p;
  i = 0;
  t = (void *) D_0047096C;
  p = (void **) arg0;
  do
  {
    p[1] = (r = acquire_render_record_buffer(0, 0.0f));
    memset_001258f8(r, 0, 0x60);
    *((s32 *) (((s8 *) r) + 4)) = 3;
    i++;
    *((s32 *) (((s8 *) r) + 0x10)) = t->x;
    *((s32 *) (((s8 *) r) + 0x14)) = 0x5000;
    *((s16 *) (((s8 *) r) + 0x18)) = 5;
    *((s16 *) (((s8 *) r) + 0x1A)) = 0;
    *((s32 *) (((s8 *) r) + 0x20)) = 0;
    *((s32 *) (((s8 *) r) + 0x24)) = 0;
    *((s32 *) (((s8 *) r) + 0x28)) = 0;
    *((s32 *) (((s8 *) r) + 0x2C)) = 0x3F800000;
    *((s32 *) (((s8 *) r) + 0x34)) = 0;
    *((s32 *) (((s8 *) r) + 0x3C)) = 0;
    *((s32 *) (((s8 *) r) + 0x30)) = 0;
    *((s32 *) (((s8 *) r) + 0x38)) = 0;
    *((s32 *) (((s8 *) r) + 0x44)) = 0;
    *((s32 *) (((s8 *) r) + 0x40)) = 0;
    *((s32 *) (((s8 *) r) + 0x48)) = 0;
    *((s32 *) (((s8 *) r) + 0x4C)) = 0;
    *((s32 *) (((s8 *) r) + 0x50)) = 0x3F800000;
    *((s32 *) (((s8 *) r) + 0x54)) = 0x3F800000;
    *((s32 *) (((s8 *) r) + 0x58)) = 0x3F800000;
    *((s32 *) (((s8 *) r) + 0x5C)) = 0x3F800000;
    p++;
  }
  while (i < 8);
}

