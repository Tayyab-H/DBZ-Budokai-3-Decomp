#include "m2c_prelude.h"

M2C_UNK FUN_00215040();
M2C_UNK FUN_002529b0();
M2C_UNK retire_tcb_record();
extern void *D_0046FE4C;

void FUN_00246e20(void *arg0)
{
  s32 temp_a0;
  s32 temp_a1;
  s8 *new_var3;
  void *new_var;
  u8 *temp_v1;
  u8 *new_var2;
  if ((*((s32 *) (((s8 *) arg0) + 0xB9C))) == 0x2A)
  {
    FUN_002529b0(1, arg0, 0);
    FUN_00215040(*((s16 *) ((new_var3 = (s8 *) (new_var = arg0)) + 0x1350)), 0x800, 0xC6);
    temp_a1 = (s32) (*((s32 *) (((s8 *) arg0) + 0x1350)));
    temp_v1 = ((u8 *) D_0046FE4C) + (temp_a1 * 0x480);
    new_var2 = temp_v1 + 0x10;
    temp_a0 = *((s32 *) (((s8 *) temp_v1) + 0x34));
    if (temp_a0 != 0)
    {
      retire_tcb_record(temp_a0, temp_a1);
      *((s32 *) (((s8 *) new_var2) + 0x24)) = 0;
    }
    *((s16 *) (((s8 *) D_0046FE4C) + 0x91A)) = 0;
  }
}


