#include "m2c_prelude.h"

M2C_UNK FUN_0020cb90();
extern u8 *D_00568B90[];
extern M2C_UNK D_00568C10[];

void FUN_00214fd0(void)
{
  int new_var;
  u8 *var_s0;
  var_s0 = D_00568B90[0];
  if (var_s0 != (&(*D_00568C10)))
  {
    do
    {
      if (*((s32 *) (((s8 *) var_s0) + 0x8)) == -1)
      {
        FUN_0020cb90(var_s0);
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0x0));
    }
    while (new_var = var_s0 != (&(*D_00568C10)));
  }
}



