#include "m2c_prelude.h"

extern s32 D_0046FE4C;
extern s32 D_00470570;

s32 FUN_00241010(s32 arg0)
{
  s8 *new_var;
  s32 temp_v1_2;
  int new_var2;
  s32 temp_v1_4;
  s32 var_a1;
  u8 *temp_v0;
  u8 *temp_v1_3;
  temp_v0 = (unsigned char *) (D_00470570 + (arg0 * 0x2020));
  temp_v1_4 = *((s32 *) (((s8 *) temp_v0) + 0x252C));
  var_a1 = 0;
  new_var = (s8 *) (temp_v0 + 0x830);
  if ((((((((u32) (temp_v1_4 - 0x28)) > (2U - 1)) && (temp_v1_4 != 0x12)) && (temp_v1_4 != 5)) && (((u32) (temp_v1_4 - 0x14)) > (2U - 1))) && (temp_v1_4 != 0x23)) && ((temp_v1_2 = *((s32 *) (new_var + 0xB9C)), (((u32) (temp_v1_2 - 0x46)) <= (2U - 1)) == 0)))
  {
    if (temp_v1_2 == 0x5C)
    {
      goto block_8;
    }
  }
  else
  {
    block_8:
    temp_v1_3 = (unsigned char *) (D_0046FE4C + (arg0 * 0x480));

    new_var = (s8 *) (temp_v1_3 + 0x10);
    temp_v1_4 = *(s32 *)(new_var + 0x14);
    if ((temp_v1_4 != (-1)) && temp_v1_4 != *(s32 *)(new_var + 0x38))
    {
      var_a1 = 1;
    }
  }
  return !(var_a1 != 0);
}

