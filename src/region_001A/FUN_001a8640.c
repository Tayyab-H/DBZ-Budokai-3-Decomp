#include "m2c_prelude.h"
M2C_UNK FUN_001a80e0();
M2C_UNK fill_default_view_projection_parameters();
M2C_UNK initialize_view_transform_parameters();
M2C_UNK memset_001258f8();
extern void (*D_00468190[])();
extern u8 *D_00470570;

void FUN_001a8640(void)
{
  u8 *base;
  u8 *part;
  u8 *inner;
  u8 *inner_part;
  u8 *dst;
  base = D_00470570;
  part = base + 0xA0;
  fill_default_view_projection_parameters(base);
  initialize_view_transform_parameters(part + 0xF0);
  initialize_view_transform_parameters(part + 0xB0);
  *((s32 *) (part + 0x130)) = 0x3F800000;
  *((s32 *) (part + 0x134)) = 0;
  inner = (s32 *) (part + 0x138);
  *((s32 *) inner) = 0;
  *((s32 *) (part + 0x13C)) = 0;
  *((s32 *) (part + 0x140)) = 0;
  *((s32 *) (part + 0x14C)) = 0;
  *((u8 **) (base + 0x260)) = part + 0xF0;
  memset_001258f8(part + 0x160, 0, 0x50);
  *((s32 *) (part + 0x180)) = 0;
  inner_part = (s32 *) (part + 0x184);
  *((s32 *) inner_part) = 0;
  *((s32 *) (part + 0x190)) = 0;
  base = D_00470570;
  inner_part = base + 0xA0;
  part = inner_part;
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

