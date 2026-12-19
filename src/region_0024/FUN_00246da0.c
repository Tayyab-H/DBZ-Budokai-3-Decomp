#include "m2c_prelude.h"

M2C_UNK FUN_00215040();
M2C_UNK retire_tcb_record();
extern void *D_0046FE4C;

void FUN_00246da0(void *arg0)
{
  s32 *new_var2;
  s32 temp_a0;
  s8 *new_var;
  s32 temp_a1;
  s8 *temp_v1;
  new_var2 = arg0;
  if ((*((s32 *) (((s8 *) new_var2) + 0xB9C))) == 0x2A)
  {
    FUN_00215040(*((s16 *) (((s8 *) new_var2) + 0x1350)), 0x800, 0xC6);
    new_var2 = &(*((s16 *) (((s8 *) arg0) + 0x1350)));
    temp_a1 = (s32) (*new_var2);
    temp_v1 = ((s8 *) D_0046FE4C) + (temp_a1 * 0x480);
    temp_a0 = *((s32 *) (((s8 *) temp_v1) + 0x34));
    new_var = temp_v1 + 0x10;
    if (temp_a0 != 0)
    {
      retire_tcb_record(temp_a0, temp_a1);
      *((s32 *) (((s8 *) new_var) + 0x24)) = 0;
    }
    *((s16 *) (((s8 *) D_0046FE4C) + 0x91A)) = 0;
  }
}



