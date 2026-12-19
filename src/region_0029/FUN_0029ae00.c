#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
extern void *D_004708B4;

void FUN_0029ae00(void)
{
  s32 temp_a0;
  u8 *new_var;
  new_var = ((u8 *) D_004708B4) + 0x19D;
  if ((*((s8 *) (((s8 *) D_004708B4) + 0x19D))) == 2)
  {
    *((s8 *) (((s8 *) D_004708B4) + 0x19D)) = 1;
    new_var++;
    new_var -= 1;
  }
  temp_a0 = *((s32 *) (((s8 *) D_004708B4) + 0x28));
  if (temp_a0 != 0)
  {
    retire_tcb_record(temp_a0, new_var);
  }
  *((s32 *) (((s8 *) D_004708B4) + 0x28)) = 0;
}


