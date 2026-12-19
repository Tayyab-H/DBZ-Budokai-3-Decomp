#include "m2c_prelude.h"

extern void *D_00470570;
extern void FUN_001b03e0();

void FUN_001b0440(void *arg0)
{
  M2C_UNK *var_v1;
  void *temp_v1;
  s8 *new_var;
  temp_v1 = *((void **) (((s8 *) D_00470570) + 0x8970));
  new_var = (s8 *) D_00470570;
  if ((temp_v1 == ((void *) 0)) || ((*((s16 *) (((s8 *) temp_v1) + 4))) != 3))
  {
    return;
  }
  *((void **) (new_var + 0x8970)) = (void *) 0;
  var_v1 = &FUN_001b03e0;
  *((s32 *) (((s8 *) arg0) + 0x30)) = 0;
  if ((&FUN_001b03e0) == ((void *) 0))
  {
    var_v1 = (void *) 0;
  }
  *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
}

