#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern M2C_UNK D_00452130[];
extern u8 *D_0046FE48;

s32 FUN_00243e50(s32 arg0, s32 arg1)
{
  s32 *temp_s0;
  s32 temp_a0;
  M2C_UNK new_var2;
  ;
  temp_s0 = (s32 *) (D_0046FE48 + (arg0 * 0x1A4));
  new_var2 = D_00452130[arg1];
  if (new_var2 != (-1))
  {
    *temp_s0 = queue_file_read_by_id(new_var2, 0, 1);
    return *temp_s0;
  }
  new_var2 = 0;
  return new_var2;
  D_0046FE48++;
  D_0046FE48--;
}




