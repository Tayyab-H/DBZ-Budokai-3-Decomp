#include "m2c_prelude.h"

M2C_UNK FUN_00208f70();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_0047079C;
extern M2C_UNK D_0058EE50[];

s32 FUN_00260940(u8 *arg0, u8 *arg1)
{
  u8 **temp_s0;
  int new_var;
  u8 *temp_s1;
  u8 **new_var2;
  new_var2 = (u8 **) (((u8 *) (&(*D_0058EE50))) + (((s32) (*(*((s32 **) (((s8 *) arg1) + 0x2C))))) * 4));
  temp_s0 = new_var2;
  temp_s1 = *temp_s0;
  if (D_0047079C != 0)
  {
    return 1;
  }
  if (((u8 *) 0) != temp_s1)
  {
    FUN_00208f70(temp_s1);
    if ((*((s32 *) (((s8 *) temp_s1) + (new_var = 0x38)))) < 0)
    {
      set_record_word_0x38_to_minus_one(temp_s1);
      *temp_s0 = (u8 *) 0;
    }
  }
  return 1;
  *temp_s0 = (u8 *) 0;
}





