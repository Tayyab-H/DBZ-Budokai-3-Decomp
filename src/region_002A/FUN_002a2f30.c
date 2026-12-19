#include "m2c_prelude.h"

M2C_UNK FUN_00283bd0();
M2C_UNK FUN_00283d00();
M2C_UNK FUN_002a0d50();
s32 FUN_002a13b0();
M2C_UNK FUN_002a13c0();
extern void *D_004708D0;
extern void FUN_002a2e50();

s32 FUN_002a2f30(void *arg0)
{
  s32 new_var;
  s32 temp_a1;
  void *temp_s0;
  temp_s0 = D_004708D0;
  temp_a1 = *((s32 *) (((s8 *) temp_s0) + 0x100));
  if (temp_a1 > 0)
  {
    new_var = temp_a1;
    FUN_00283d00(0x9500, new_var, 1, 0x11403000);
    FUN_00283bd0(*((s32 *) (((s16 *) (((s8 *) (((s8 *) temp_s0) + 0x110)) + ((*((s32 *) (((s8 *) temp_s0) + (((((0xFC & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu) & 0xFFFFFFFFu)))) * 4))) + 0x0)));
    *((s32 *) (((s8 *) temp_s0) + 0xFC)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0xFC))) + 1);
    FUN_002a0d50(0);
    *((void **) (((s8 *) arg0) + 0x10)) = (void *) (&FUN_002a2e50);
    return 3;
  }
  FUN_002a13c0(FUN_002a13b0(new_var) + 1);
  return 1;
}

