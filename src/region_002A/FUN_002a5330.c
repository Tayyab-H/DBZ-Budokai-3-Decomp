#include "m2c_prelude.h"

M2C_UNK FUN_001313b0();
f32 FUN_002b06a0();
extern s32 D_004700B0;
extern f32 D_004708DC;

s32 FUN_002a5330(void *arg0)
{
  f32 temp_f0;
  FUN_001313b0();
  temp_f0 = D_004708DC + (((f32) D_004700B0) * FUN_002b06a0());
  D_004708DC = temp_f0;
  if (temp_f0 < 0.0f)
  {
    D_004708DC = (temp_f0 = 0.0f);
    D_004708DC = temp_f0;
    *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
    return 1;
  }
  return 3;
}


