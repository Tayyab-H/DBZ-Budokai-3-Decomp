#include "m2c_prelude.h"

M2C_UNK FUN_002a12e0();
M2C_UNK FUN_002a12f0();
M2C_UNK FUN_002a1300();
M2C_UNK FUN_002a1320();

s32 FUN_002a3020(void *arg0, void *arg1)
{
  s32 temp_s0;
  s32 temp_s1;
  s32 temp_s2;
  s32 new_var;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 8));
  new_var = temp_s0;
  temp_s1 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_s0 = *((s32 *) (((s8 *) temp_v0) + 0));
  temp_s2 = new_var;
  FUN_002a1320(*((s32 *) (((s8 *) temp_v0) + 0xC)));
  FUN_002a12e0(temp_s2);
  FUN_002a1300(temp_s1);
  FUN_002a12f0(temp_s0);
  return 1;
}


