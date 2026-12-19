#include "m2c_prelude.h"

M2C_UNK FUN_002a0750();
M2C_UNK FUN_002a09a0();
extern u8 D_005AB610[];

s32 FUN_002a40a0(s32 **arg0, void *arg1)
{
  s32 temp_s0;
  void *temp_s1;

  temp_s0 = *M2C_FIELD(arg1, s32 **, 0x2C);
  temp_s1 = D_005AB610 + (**arg0 * 0xF0) + (temp_s0 * 0x18);
  FUN_002a0750(temp_s0, M2C_FIELD(temp_s1, s32 *, 0x14), (temp_s0 << 8) + 0x850000, 0);
  FUN_002a09a0(temp_s0, M2C_FIELD(temp_s1, s32 *, 0x10));
  return 1;
}

