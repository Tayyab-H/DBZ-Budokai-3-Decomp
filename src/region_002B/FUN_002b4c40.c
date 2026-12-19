#include "m2c_prelude.h"

extern u8 *D_00470900;

void FUN_002b4c40(s32 arg0)
{
  u8 *temp_a0;
  u8 *new_var;
  s32 idx = arg0 >> 1;
  int new_var2;
  new_var2 = ((idx << 3) - idx) << 3;
  temp_a0 = D_00470900 + ((new_var2 + idx) * 8);
  new_var = temp_a0 + 0x48;
  if ((*((s32 *) (temp_a0 + 0x54))) == 4)
  {
    *((s32 *) (new_var + 0xC)) = 5;
  }
}


