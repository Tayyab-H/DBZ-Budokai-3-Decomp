#include "m2c_prelude.h"

void * FUN_0021c620();

void FUN_00225c50(s32 *arg0)
{
  s16 temp_a0;
  s8 *new_var;
  void *temp_v0;
  temp_v0 = FUN_0021c620(*arg0);
  *((s16 *) (((s8 *) temp_v0) + 0x5C)) = (s16) ((*((s16 *) (((s8 *) temp_v0) + 0x5C))) + 1);
  temp_a0 = *((s16 *) (((s8 *) temp_v0) + 0x5C));
  new_var = (s8 *) temp_v0;
  if ((*((s16 *) (new_var + 0x5E))) < temp_a0)
  {
    *((s16 *) (new_var + 0x5E)) = temp_a0;
  }
}

