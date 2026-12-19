#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_00208e50 (.L00208F50). */

M2C_UNK FUN_00208f70();
extern s32 D_0051D9A0[];
extern u8 *D_00568440[16];
extern M2C_UNK D_00568480[];

void FUN_00208e50(s32 arg0, unsigned long long arg1)
{
  int new_var4;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 new_var3[2];
  int new_var2;
  u8 *var_s2;
  u8 *new_var;
  u8 *var_s2_2;
  if ((*D_0051D9A0) != 0)
  {
    new_var3[1] = arg0 & 0xFFFF0000;
    new_var3[0] = arg0 & 0xFFFFu;
    if (new_var3[1] == 0)
    {
      new_var3[1] = 0xFFFF0000;
    }
    switch (arg1)
    {
      new_var4 = 0;
      case 0:
        var_s2 = D_00568440[0];
        new_var3[0] = new_var3[0];
        new_var2 = var_s2 != (&(*D_00568480));
        if (new_var2)
      {
        do
        {
          temp_a0 = *((s32 *) (((s8 *) var_s2) + 8));
          if ((temp_a0 & new_var3[1]) && (temp_a0 & new_var3[0]))
          {
            FUN_00208f70(var_s2);
          }
          var_s2 = *((u8 **) (((s8 *) var_s2) + 0));
        }
        while (var_s2 != (&(*D_00568480)));
        return;
      }
        break;

      case 1:
        var_s2_2 = D_00568440[0];
        temp_a0_2 = var_s2_2 != (&(*D_00568480));
        if (temp_a0_2)
      {
        do
        {
          ;
          if (((*((s32 *) (((s8 *) var_s2_2) + 8))) & new_var3[1]) && (new_var3[0] == (new_var3[0] & (*((s32 *) (((s8 *) var_s2_2) + 8))))))
          {
            FUN_00208f70(var_s2_2);
          }
          var_s2_2 = *((u8 **) (((s8 *) var_s2_2) + 0));
        }
        while (new_var2 = var_s2_2 != (&(*D_00568480)));
      }
        break;

    }

  }
}







