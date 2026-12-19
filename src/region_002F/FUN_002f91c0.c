#include "m2c_prelude.h"

M2C_UNK FUN_002f84a0();
M2C_UNK FUN_002f8c60();
M2C_UNK FUN_002f8de0();
M2C_UNK FUN_002f8eb0();

void FUN_002f91c0(void *arg0, s64 arg1)
{
  int var_a1;
  s8 *new_var2;
  int var_a2;
  long long new_var4;
  s16 var_s0;
  s8 *new_var;
  void *temp_s1;
  s8 *new_var3;
  void *temp_v0;
  u8 *var_a1_2;
  var_s0 = 0;
  if (arg0 != ((void *) 0))
  {
    temp_s1 = *((void **) (((s8 *) arg0) + 0x30));
    temp_v0 = *((void **) (((s8 *) temp_s1) + 0x34));
    if (temp_v0 != ((void *) 0))
    {
      var_s0 = *((s8 *) (((s8 *) temp_v0) + 2));
    }
    new_var2 = (s8 *) temp_s1;
    *((s64 *) (new_var2 + 0x10)) = arg1;
    *((s8 *) (new_var2 + 0xC)) = 0;
    var_a1 = 0;
    do
    {
      if ((*((s64 *) (new_var2 + 0x10))) & (((s64) 1) << var_a1))
      {
        *((s8 *) (new_var2 + 0xC)) = (s8) ((*((s8 *) (new_var2 + 0xC))) + 1);
      }
      var_a1 += 1;
    }
    while (var_a1 < 0x27);
    FUN_002f8eb0(temp_s1, var_a1);
    var_a2 = 0;
    var_a1_2 = temp_s1;
    new_var3 = (new_var = new_var2);
    new_var4 = 1;
    do
    {
      if ((*((s64 *) (new_var3 + 0x10))) & (new_var4 << var_a2))
      {
        *((s8 *) (((s8 *) var_a1_2) + 0x3A)) = (s8) var_a2;
        var_a1_2 += 0x1C;
      }
      var_a2 += 1;
    }
    while (var_a2 < 0x27);
    *((void **) (new_var2 + 0x34)) = (void *) (((u8 *) temp_s1) + 0x38);
    FUN_002f8de0(temp_s1, var_a1_2, var_a2);
    FUN_002f8c60(temp_s1);
    FUN_002f84a0(temp_s1, var_s0);
  }
}






