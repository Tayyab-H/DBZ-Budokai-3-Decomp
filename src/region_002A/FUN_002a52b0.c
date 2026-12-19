#include "m2c_prelude.h"

M2C_UNK FUN_001313b0();
f32 FUN_002b06a0();
extern s32 D_004700B0;
extern f32 D_004708DC;
extern void FUN_002a5330();

s32 FUN_002a52b0(void *arg0, void *arg1)
{
  s8 *new_var;
  f32 temp_f0;
  D_004708DC = *(*((f32 **) (((s8 *) arg1) + 0x2C)));
  *((void **) (((s8 *) arg0) + 0x10)) = (void *) (&FUN_002a5330);
  FUN_001313b0();
  temp_f0 = D_004708DC + (((f32) D_004700B0) * FUN_002b06a0());
  new_var = (s8 *) arg0;
  D_004708DC = temp_f0;
  if (temp_f0 < 0.0f)
  {
    D_004708DC = temp_f0;
    D_004708DC = 0.0f;
    *((M2C_UNK **) (new_var + 0x10)) = (void *) 0;
    return 1;
  }
  if (arg0)
  {
    return 3;
    temp_f0++;
  }
  else
  {
    temp_f0--;
    return 3;
  }
}




