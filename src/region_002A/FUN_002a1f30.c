#include "m2c_prelude.h"

extern u8 *D_004708D0;
extern s8 D_004B4BE9[16];
extern u8 D_004E570D[16];
extern u32 D_004E6560[0xAC48];

void FUN_002a1f30(void)
{
  s32 i;
  u8 *base = (u8 *) D_004E6560;
  s32 bits = 0;
  u8 *new_var;
  for (i = 0; i < 0x26; i++)
  {
    s32 shift = (i % 16) * 2;
    if (((s32) ((D_004E6560[i / 16] & (3 << shift)) >> shift)) > 0)
    {
      bits |= 1 << i;
    }
  }

  if (((bits & 0x23C9D) == 0x23C9D) && (base[0x2B11D] < D_004E570D[0]))
  {
    u8 *p;
    base[0x2B11D]++;
    p = D_004708D0;
    new_var = p + 0x100;
    *((s32 *) (new_var + ((*((s32 *) (p + 0xF8))) * 4))) = 0x204;
    (*((s32 *) (p + 0xF8)))++;
    D_004B4BE9[0] = 1;
  }
}

