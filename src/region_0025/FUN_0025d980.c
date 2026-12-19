#include "m2c_prelude.h"

M2C_UNK FUN_0020de40();
M2C_UNK retire_tcb_record();
extern void *D_0046FE4C;
extern void *D_00470570;

void FUN_0025d980(void *arg0)
{
  s16 temp_a1;
  unsigned int new_var;
  s32 var_v1;
  if (D_00470570 != ((void *) 0))
  {
    var_v1 = *((s32 *) (((s8 *) D_00470570) + 0x88EC));
  }
  else
  {
    var_v1 = 0;
  }
  if (var_v1 == 0)
  {
    temp_a1 = *((s16 *) (((s8 *) D_0046FE4C) + 0x916));
    switch (temp_a1)
    {
      case 0:
        FUN_0020de40(*((s32 *) (((s8 *) arg0) + 0x30)), temp_a1);
        *((s16 *) (((s8 *) D_0046FE4C) + 0x916)) = 1;
        return;

      new_var = temp_a1;
      case 1:
        retire_tcb_record(new_var);
        *((s16 *) (((s8 *) D_0046FE4C) + 0x916)) = 2;
        break;

    }

  }
}

