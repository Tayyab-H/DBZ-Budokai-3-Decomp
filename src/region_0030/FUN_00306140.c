#include "m2c_prelude.h"
extern s32 D_00458DE0[];
extern s32 D_00458DE8[];
extern u8 *D_0047097C;
extern u8 D_004E0660[];
extern u8 D_004E6560[];

void FUN_00306140(void)
{
  u8 *p = D_0047097C;
  s32 count;
  s32 new_var3[2];
  s32 offset = 0;
  u8 *new_var2;
  new_var2 = D_004E6560;
  count = 0;
  new_var3[1] = 0x14;
  for (new_var3[0] = 0; new_var3[0] < 2; new_var3[0]++, offset += 1)
  {
    s32 value = *((s32 *) ((D_00458DE0 + ((*((s32 *) (p + 0xC))) * 3)) + offset));
    if (new_var2[value + 0x2AF19] < D_004E0660[(value * 0x28) + 0xD])
    {
      *((s32 *) ((p + 0x14) + (count * 4))) = value;
      count++;
    }
  }

  *((s32 *) ((p + new_var3[1]) + (count * 4))) = D_00458DE8[(*((s32 *) (p + 0xC))) * 3];
  *((s32 *) (p + 0x10)) = count + 1;
}

