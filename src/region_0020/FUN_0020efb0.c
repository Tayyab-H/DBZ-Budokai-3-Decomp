#include "m2c_prelude.h"

M2C_UNK FUN_00208f70();
extern u8 *D_00470570;
extern M2C_UNK D_00568C90[];

void FUN_0020efb0(s32 arg0)
{
  int new_var;
  u8 *temp_a0;
  u8 *temp_s0;
  u8 **new_var2;
  u32 var_v1;
  temp_s0 = (&(*(temp_a0 = D_00568C90))) + (arg0 * 0x2140);
  new_var = arg0 * 0x84;
  new_var2 = (u8 **) (((s8 *) temp_s0) + 0x20E8);
  if (D_00470570 != ((u8 *) 0))
  {
    var_v1 = *((s32 *) (((s8 *) D_00470570) + 0x88EC));
  }
  else
  {
    var_v1 = 0;
  }
  new_var2 = (u8 **) (((s8 *) temp_s0) + 0x0);
  if (var_v1 == 0)
  {
    temp_a0 = new_var2[0x83A];
    if (temp_a0 != ((u8 *) 0))
    {
      FUN_00208f70(temp_a0, new_var, D_00470570);
      if ((*((s32 *) (((s8 *) new_var2[0x83A]) + 0x38))) < 0)
      {
        new_var2[0x83A] = (u8 *) 0;
      }
    }
  }
}



