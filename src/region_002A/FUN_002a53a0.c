#include "m2c_prelude.h"

M2C_UNK FUN_001313b0();
f32 FUN_002b06a0();
extern s32 D_004700B0;
extern f32 D_004708DC;
extern void FUN_002a5330();

s32 FUN_002a53a0(void *arg0)
{
  f32 temp_f0;
  s8 *new_var;
  D_004708DC = 1.0f;
  D_004700B0 = 0;
  new_var = (s8 *) arg0;
  *((M2C_UNK **) (new_var + 0x10)) = (M2C_UNK *) FUN_002a5330;
  FUN_001313b0();
  temp_f0 = D_004708DC + (((f32) D_004700B0) * FUN_002b06a0());
  D_004708DC = temp_f0;
  if (temp_f0 < 0.0f)
  {
    temp_f0 = 0.0f;
    D_004708DC = temp_f0;
    D_004708DC = temp_f0;
    *((M2C_UNK **) (new_var + 0x10)) = (void *) 0;
    return 1;
  }
  if (new_var)
  {
    return 3;
  }
  else
  {
    return 3;
    D_004700B0++;
    D_004700B0--;
  }
}



