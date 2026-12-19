#include "m2c_prelude.h"

s32 FUN_00243e50();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046EE50[];
extern u8 *D_0046FE44;
extern u8 *D_0046FE48;

s32 FUN_002becb0(s32 arg0, unsigned int arg1)
{
  unsigned int new_var;
  u8 *new_var2;
  int new_var4;
  s16 temp_s1;
  int var_s0;
  s8 *new_var3;
  u8 *temp_s2;
  temp_s1 = ((s16 *)D_0046EE50)[arg0];
  var_s0 = arg1;
  if (temp_s1 != 7)
  {
    new_var4 = temp_s2 && temp_s2;
    if (new_var4 && temp_s2)
    {
    }
  }
  else
  {
    if (arg1 == 3)
    {
      var_s0 = 4;
    }
  }
  *((s32 *) (((s8 *) (new_var3 = D_0046FE48)) + 0x3C8)) = queue_file_read_by_id(0xC, 0, 1);
  temp_s2 = new_var3;
  *((s16 *) (((s8 *) D_0046FE44) + 0x102)) = 1;
  arg0 = FUN_00243e50(0, temp_s1, temp_s2);
  temp_s2 = (new_var2 = D_0046FE44);
  new_var = 0;
  memset_001258f8(temp_s2, new_var, 0x80);
  *((s32 *) (((s8 *) temp_s2) + 0)) = 0;
  *((s32 *) (((s8 *) temp_s2) + 4)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_s2) + 8)) = 0;
  *((s32 *) (((s8 *) temp_s2) + 0xC)) = 0x3F800000;
  *((s8 *) (((s8 *) temp_s2) + 0x38)) = 0;
  *((s16 *) (((s8 *) temp_s2) + 0x34)) = var_s0;
  *((s16 *) (((s8 *) temp_s2) + 0x36)) = temp_s1;
  return arg0;
}




