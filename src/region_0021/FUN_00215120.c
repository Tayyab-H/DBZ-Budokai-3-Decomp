#include "m2c_prelude.h"

M2C_UNK FUN_00209390(s32 arg0);
extern u8 *D_00568B90[];
extern M2C_UNK D_00568C10[];

void FUN_00215120(s16 arg0, s16 arg1, s16 arg2)
{
  s8 *new_var2;
  u8 *new_var;
  s32 temp_v1;
  s16 temp_s1;
  s16 temp_s0;
  u8 *var_s4;
  u8 *temp_s3;
  var_s4 = D_00568B90[0];
  if (var_s4 != (&(*D_00568C10)))
  {
    temp_s1 = arg1;
    temp_s0 = arg2;
    do
    {
      new_var2 = (s8 *) var_s4;
      if (((arg0 == (-1)) || ((*((s16 *) (new_var2 + 0x1C))) == arg0)) && ((*((s16 *) (new_var2 + 0x1E))) & temp_s1))
      {
        new_var = var_s4 + 0x20;
        if ((*((s16 *) (new_var2 + 0x68))) == temp_s0)
        {
          temp_s3 = new_var;
          temp_v1 = *((s32 *) (var_s4 + 0x10));
          if (temp_v1 != 0)
          {
            FUN_00209390(temp_v1);
          }
          else
          {
            temp_s3 = new_var;
            if ((*((s32 *) (temp_s3 + 0x34))) > 0)
            {
              *((s32 *) (var_s4 + 8)) = -1;
              temp_v1 = *((s32 *) (var_s4 + 0xC));
              if (temp_v1 > 0)
              {
                ((M2C_UNK (*)(u8 *)) temp_v1)(var_s4);
              }
              *((s16 *) (temp_s3 + 0x4A)) = 0;
            }
          }
          *((s16 *) (temp_s3 + 0x48)) = 0;
        }
      }
      var_s4 = *((u8 **) var_s4);
    }
    while (var_s4 != (&(*D_00568C10)));
  }
}

