#include "m2c_prelude.h"

void FUN_001a80e0(void);
extern void (*D_00468190[])(void);
extern u8 *D_00470570;

void FUN_001a8300(void)
{
  u8 *base;
  u8 *part;
  u8 *inner;
  u8 *inner_part;
  u8 *dst;
  base = D_00470570;
  part = base + 0xA0;
  FUN_001a80e0();
  if ((*((u8 **) (base + 0x260))) == (part + 0xB0))
  {
    inner = D_00470570;
    if ((base && base) && base)
    {
    }
    inner_part = inner + 0xA0;
    if ((*((s32 *) (inner + 0x88EC))) == 0)
    {
      D_00468190[*((s32 *) (inner_part + 0x184))]();
      *((f32 *) (inner_part + 0x13C)) += (*((f32 *) (inner_part + 0x130))) * (*((f32 *) (inner + 0x88F0)));
    }
  }
  *((s32 *) (base + 0x264)) = *((s32 *) (base + 0x260));
  if ((*((s32 *) (((0, base)) + 0x88EC))) == 0)
  {
    dst = part + 0x1B0;
    /* VU0 macro code */
asm {
sqc2 vf0, 0(dst)
}
  }
}

