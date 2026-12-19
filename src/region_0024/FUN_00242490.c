#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern s32 D_0046FE48;

void FUN_00242490(s32 arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 *new_var4;
  int var_s0;
  s8 *new_var;
  s32 *var_s1;
  unsigned int new_var2;
  var_s1 = (s32 *) (D_0046FE48 + (arg0 * 0x1A4));
  new_var2 = 0;
  new_var = (s8 *) var_s1;
  new_var4 = &(*((s32 *) (new_var + new_var2)));
  if ((*((s32 *) (new_var + 4))) != new_var2)
  {
    release_file_work_reference(*new_var4, arg0 * 0xF);
    *((s32 *) (new_var + new_var2)) = new_var2;
    *((s32 *) (new_var + 4)) = new_var2;
  }
  else
  {
    temp_a0 = *((s32 *) (new_var + new_var2));
    if (temp_a0 != new_var2)
    {
      release_file_request(temp_a0, new_var2);
      new_var = (s8 *) var_s1;
      *((s32 *) (new_var + new_var2)) = new_var2;
      new_var2 = new_var2;
    }
  }
  var_s0 = new_var2;
  if (!new_var2)
  {
  }
  do
  {
    temp_a0_2 = *((s32 *) (new_var + 0xD4));
    if (temp_a0_2 != new_var2)
    {
      release_pool_block(temp_a0_2);
    }
    var_s0 += 1;
    *((s32 *) (new_var + 0xD4)) = new_var2;
    new_var += 4;
  }
  while (var_s0 < 0x30);
}





