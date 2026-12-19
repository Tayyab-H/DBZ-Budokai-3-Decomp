#include "m2c_prelude.h"

M2C_UNK FUN_00208f70();
extern s32 D_0047062C;
extern M2C_UNK D_0051C770[];
extern s32 D_0051C770[];

void FUN_001f20a0(u8 *arg0)
{
  int new_var2;
  s32 *p30 = (s32 *) (arg0 + 0x30);
  s32 var_a1;
  s32 *var_a0;
  int new_var;
  FUN_00208f70(*((s32 *) (((s8 *) arg0) + 0x58)));
  if ((*((s32 *) (((s8 *) (*((u8 **) (p30 + 10)))) + 0x38))) < 0)
  {
    new_var = new_var2;
    var_a1 = 0;
    new_var2 = (new_var = 1);
    new_var2 = 4;
    var_a0 = &(*D_0051C770);
    loop_2:
    if (((u8 *) (*var_a0)) == arg0)
    {
      *((u8 **) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x28)))) + 0x24)) = (u8 *) (*((u8 **) (((s8 *) arg0) + 0x24)));
      *((u8 **) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x24)))) + 0x28)) = (u8 *) (*((u8 **) (((s8 *) ((0, arg0))) + 0x28)));
      ((s32 *) D_0051C770)[var_a1] = 0;
      D_0047062C -= new_var;
      return;
    }

    var_a1 += 1;
    var_a0 += new_var;
    if (var_a1 >= 0x100)
    {
    }
    else
    {
      goto loop_2;
    }
  }
}





