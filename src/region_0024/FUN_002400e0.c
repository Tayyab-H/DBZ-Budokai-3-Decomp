#include "m2c_prelude.h"

M2C_UNK FUN_00254100();
M2C_UNK release_file_work_reference();
extern u8 *D_0046FDFC;
extern u8 *D_00470570;
extern M2C_UNK D_0058BF50[];

void FUN_002400e0(void)
{
  s8 *var_s2;
  u8 *new_var2;
  s32 temp_a0;
  s32 temp_a0_2;
  u8 *var_s1;
  s32 var_s0;
  s8 *new_var;
  var_s0 = 0;
  new_var = (s8 *) D_00470570;
  var_s1 = D_0046FDFC;
  if (0 < (*((s32 *) (new_var + 0x88D8))))
  {
    var_s2 = &(*D_0058BF50);
    do
    {
      temp_a0 = *((s32 *) (((s8 *) var_s2) + 0x10));
      if (temp_a0 != 0)
      {
        release_file_work_reference(temp_a0);
      }
      *((s32 *) (var_s2 + 0x10)) = 0;
      *((s32 *) (((s8 *) var_s1) + 0xE8C)) = 0;
      temp_a0_2 = *((s32 *) (((s8 *) var_s1) + 0xEC0));
      new_var2 = D_0046FDFC;
      if (temp_a0_2 != 0)
      {
        FUN_00254100(temp_a0_2);
      }
      var_s0 += 1;
      var_s2 += 4;
      var_s1 += 4;
    }
    while (var_s0 < (*((s32 *) (((s8 *) D_00470570) + 0x88D8))));
    var_s2++;
    var_s2--;
  }
  var_s1 = new_var2;
}



