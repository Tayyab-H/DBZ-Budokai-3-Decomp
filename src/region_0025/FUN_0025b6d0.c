#include "m2c_prelude.h"

typedef struct { float x, y, z, w; } V4;
u8 *FUN_0020d9f0(s32);
u8 *FUN_00215320(s16, s32);
void memcpy_00125740(void *, void *, s32);
extern void FUN_00212560();
extern void FUN_0020f970();
extern void FUN_00211650();

void FUN_0025b6d0(u8 *arg0)
{
  s32 id;
  u8 *p;
  id = *((s32 *) ((*((u8 **) (arg0 + 8))) + 0x1350));
  p = FUN_0020d9f0(*((s32 *) arg0));
  p += 0x10;
  /* VU0 macro code */ asm { sqc2 vf0, 0(p) }
  p = FUN_00215320(id, 0x80);
  if (p != 0)
  {
    *((void **) (p + 8)) = FUN_00211650;
    *((s32 *) (p + 0xC)) = 0;
    *((f32 *) (p + 0x18)) = *((f32 *) (arg0 + 0x20));
    p = FUN_00215320(id, 0x100);
    if (p != 0)
    {
      *((void **) (p + 8)) = FUN_0020f970;
      *((void **) (p + 0xC)) = FUN_00212560;
      *((f32 *) (p + 0x18)) = *((f32 *) (arg0 + 0x20));
      memcpy_00125740(p + 0x20, arg0, 0x58);
    }
  }
}

