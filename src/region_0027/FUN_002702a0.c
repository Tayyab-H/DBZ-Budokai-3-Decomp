#include "m2c_prelude.h"

extern u8 *D_004707FC;
extern s64 D_004E0660[];
extern M2C_UNK D_0059CA9D[];

void FUN_002702a0(u8 *arg0, s32 arg1)
{
  s8 *new_var3;
  M2C_UNK *new_var2;
  u8 *new_var5[2];
  s32 *var_t1;
  s32 new_var[2];
  int new_var4;
  new_var3 = (s8 *) arg0;
  *((s32 *) (((s8 *) arg0) + 0)) = arg1;
  new_var2 = (&(*D_004E0660)) + (arg1 * 5);
  if ((*((s32 *) (((s8 *) D_004707FC) + 0x40))) == 1)
  {
    new_var5[0] = (s8 *) arg0;
    *((u8 *) (new_var5[0] + 7)) = 0U;
    if (!((*((u8 *) (((s8 *) new_var2) + 0xB))) & 1))
    {
      *((u8 *) (new_var5[0] + 7)) = (u8) ((*((u8 *) (new_var3 + 7))) | 1);
      return;
      *((u8 *) (new_var5[0] + 7)) = 0U;
    }
    new_var[1] = 0;
    new_var[0] = 0;
    var_t1 = *((s32 **) (((s8 *) D_004707FC) + 0x64));
    new_var5[1] = &(*D_0059CA9D);
    loop_4:
    if (arg1 == (*var_t1))
    {
      new_var[1] += 1;
    }
    else
    {
      new_var[0] += 1;
      var_t1++;
      if (new_var[0] < 4)
      {
        goto loop_4;
      }
    }

    var_t1 += 4;
    if (new_var[1] > 0)
    {
      *((u8 *) (new_var5[0] + 7)) = (u8) ((*((u8 *) (new_var5[0] + 7))) | 4);
      var_t1--;
      return;
    }
    new_var2 = (new_var5[1] = (s32 *) (((s8 *) D_004707FC) + 0x44));
    new_var4 = *new_var2;
    new_var4 = 1 - new_var4;
    new_var5[1] = &(*D_0059CA9D);
    if (((s32) (*(arg1 + (new_var5[1] - (-(new_var4 * 0xD680)))))) > 0)
    {
      *((u8 *) (new_var5[0] + 7)) = (u8) ((*((u8 *) (new_var5[0] + 7))) | 2);
    }
  }
}




