#include "m2c_prelude.h"

extern void *D_0046FE44;

void FUN_002be4e0(void *arg0)
{
  s32 temp_a0;
  s32 var_v1;
  s8 *new_var;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x14));
  new_var = (s8 *) D_0046FE44;
  switch (temp_a0)
  {
    case 0:
      var_v1 = (*((s32 *) (new_var + 0x2C))) | 2;
      *((s32 *) (new_var + 0x2C)) = var_v1;
      break;
    case 1:
      var_v1 = (*((s32 *) (new_var + 0x2C))) & (~2);
      *((s32 *) (new_var + 0x2C)) = var_v1;
      break;
  }
}
