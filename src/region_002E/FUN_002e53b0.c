#include "m2c_prelude.h"

M2C_UNK FUN_002e5260();
M2C_UNK memset_001258f8();

void FUN_002e53b0(void *arg0, u16 arg1)
{
  int var_a3;
  s32 temp_a1;
  u8 temp_a2;
  s8 *new_var;
  int var_s0;
  u16 *var_a2;
  *((u16 *) (((s8 *) arg0) + 0xD2)) = arg1;
  var_s0 = 0;
  *((u16 *) (((s8 *) arg0) + 0xD4)) = arg1;
  new_var = (s8 *) arg0;
  memset_001258f8(((u8 *) arg0) + 0xD6, -1, 0x1A);
  var_a3 = 0;
  var_a2 = arg0;
  do
  {
    if ((*((u16 *) (new_var + (0xD2 & 0xFFu)))) & (1 << var_a3))
    {
      *((s16 *) (((s8 *) var_a2) + 0xD6)) = var_a3;
      var_s0 += 1;
      var_a2 += 1;
    }
    var_a3 += 1;
  }
  while (var_a3 < 0xD);
  *((u8 *) (new_var + 0xF3)) = var_s0;
  temp_a2 = *((u8 *) (new_var + 0xF3));
  temp_a1 = temp_a2 * 0xC;
  *((s32 *) (new_var + 0x104)) = (s32) (0x10000 / temp_a1);
  if ((*((u8 *) (new_var + 0xF4))) == 2)
  {
    FUN_002e5260(arg0, temp_a1, temp_a2, var_a3);
  }
}



