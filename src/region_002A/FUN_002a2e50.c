#include "m2c_prelude.h"

M2C_UNK FUN_00283bd0();
s32 FUN_00283bf0();
M2C_UNK FUN_00283c20();
M2C_UNK FUN_00283d00();
M2C_UNK FUN_002a0d50();
s32 FUN_002a13b0();
M2C_UNK FUN_002a13c0();
extern void *D_004708D0;

s32 FUN_002a2e50(void *arg0)
{
  s32 temp_s1_2;
  void *temp_s0;
  void *temp_s1;
  void *var_a0;
  s8 *new_var;
  var_a0 = arg0;
  temp_s0 = D_004708D0;
  temp_s1 = var_a0;
  new_var = (s8 *) temp_s0;
  if ((*((s32 *) (new_var + 0xFC))) >= (*((s32 *) (new_var + 0xF8))))
  {
    temp_s1_2 = FUN_00283bf0();
    var_a0 = (void *) 1;
    if (temp_s1_2 >= 8)
    {
      FUN_002a0d50(1);
      FUN_002a13c0(FUN_002a13b0() + 1);
      *((s32 *) (((s8 *) temp_s1) + 0x10)) = 0;
      return 1;
    }
  }
  if (FUN_00283bf0(var_a0) >= 8)
  {
    temp_s1_2 = *(s32 *) (((*(s32 *) (new_var + 0xFC) << 2) + (u32) new_var) + 0x100);
    FUN_00283c20();
    FUN_00283d00(0x9500, temp_s1_2, 1, 0x11403000);
    FUN_00283bd0(*(s32 *) (((*(s32 *) (new_var + 0xFC) << 2) + (u32) new_var) + 0x110));
    *((s32 *) (new_var + 0xFC)) = (s32) ((*((s32 *) (new_var + 0xFC))) + 1);
  }
  return 3;
}

