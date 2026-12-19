#include "m2c_prelude.h"

void * FUN_0021c620();
M2C_UNK FUN_0023a890();

void FUN_00225f30(void *arg0)
{
  s8 *new_var;
  s8 *new_var2;
  s32 temp_a0;
  void *temp_v0;
  temp_v0 = FUN_0021c620(*((s32 *) (((s8 *) arg0) + 0)));
  *((s32 *) (((s8 *) temp_v0) + 0)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0))) | 1);
  new_var = (s8 *) arg0;
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = (s32) (*((s32 *) (new_var + 4)));
  FUN_0023a890(*((s32 *) (new_var + 0)), *((s32 *) (new_var + 4)));
  new_var2 = (s8 *) temp_v0;
  temp_a0 = *((s32 *) (new_var + 4));
  if ((*((s16 *) (((s8 *) temp_v0) + 0x50))) < temp_a0)
  {
    *((s16 *) (new_var2 + 0x50)) = (s16) temp_a0;
  }
}

