#include "m2c_prelude.h"

extern u8 *D_00568B90[];
extern M2C_UNK D_00568C10[];

void FUN_00215230(s16 arg0, s16 arg1)
{
  s8 *new_var2;
  s32 temp_v1;
  s64 temp_s1;
  u8 *var_s2;
  var_s2 = D_00568B90[0];
  if (var_s2 != (&(*D_00568C10)))
  {
    s64 new_var;
    temp_s1 = arg0;
    new_var = arg1;
    do
    {
      new_var2 = (s8 *) var_s2;
      if (((temp_s1 == (-1)) || ((*((s16 *) (new_var2 + 0x1C))) == temp_s1)) && ((*((s16 *) (new_var2 + 0x1E))) & new_var))
      {
        *((s32 *) (new_var2 + 8)) = -1;
        temp_v1 = *((s32 *) (new_var2 + 0xC));
        if (temp_v1 > 0)
        {
          ((M2C_UNK (*)(u8 *)) temp_v1)(var_s2);
        }
      }
      var_s2 = *((u8 **) (((s8 *) var_s2) + 0));
    }
    while (temp_v1 = var_s2 != (&(*D_00568C10)));
  }
}




