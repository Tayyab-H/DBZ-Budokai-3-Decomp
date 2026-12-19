#include "m2c_prelude.h"

extern void FUN_002e8f00(void *, s32, s32);
extern s8 D_004B4B41[];
extern s8 D_004B4B59[];
extern s8 D_004DFF96[];
extern u16 D_004E0112[];
extern u8 D_005C4150[];
extern s16 D_005C9F04[];

s64 FUN_00307270(s8 *arg0)
{
  s16 index = D_005C9F04[0];
  s16 slot = arg0[0];
  s64 result = -1;
  u8 *dst;
  if (index != (-1))
  {
    if (index < 1000)
    {
      D_004DFF96[index] = 1;
    }
    else
    {
      result = (s16) (index - 1000);
      D_004E0112[0] |= (u16) (1 << result);
    }
  }
  dst = dst + (((s16) slot) * 12);
  dst = (dst = D_005C4150);
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x258)) = arg0[4];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x259)) = arg0[5];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25A)) = arg0[6];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25B)) = arg0[7];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25C)) = arg0[8];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25D)) = arg0[9];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25E)) = arg0[10];
  *((s8 *) ((dst + (((s16) slot) * 12)) + 0x25F)) = arg0[11];
  *((s32 *) ((dst + (((s16) slot) * 12)) + 0x260)) = *((s32 *) (arg0 + 12));
  FUN_002e8f00(dst, D_004B4B41[0], D_004B4B59[0]);
  return result;
}


