#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern u8 *D_00470570;
extern u8 D_00492FC0[];

void FUN_001ac240(void)
{
  u8 *base;
  int i;
  u8 *p;
  s16 idx;
  u8 *e;
  base = D_00470570;
  i = 0;
  if (i < *((s32 *)(base + 0x88D8)))
  {
    p = base;
    do
    {
    idx = *((s16 *) (p + 0x1BD4));
    if (idx > (-1))
    {
      e = D_00492FC0 + (idx * 0xB8);
      *((s16 *) (e + 0xC)) = 0;
      *((s16 *) (e + 0xE)) = 0;
      *((s16 *) (e + 0x10)) = 0;
      *((s16 *) (e + 0x12)) = 0;
      *((s16 *) (e + 0x6C)) = 0;
      *((s16 *) (e + 0x6E)) = 0;
      *((s16 *) (e + 0x70)) = 0;
      *((s16 *) (e + 0x72)) = 0;
      memset_001258f8(e + 0x28, 0, 0x40);
      memset_001258f8(e + 0x74, 0, 0x40);
    }
    p += 0x2020;
    ++i;
    } while (i < *((s32 *)(base + 0x88D8)));
  }
}

