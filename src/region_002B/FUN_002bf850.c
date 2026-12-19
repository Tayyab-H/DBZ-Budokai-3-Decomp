#include "m2c_prelude.h"

M2C_UNK FUN_00208e50();
M2C_UNK FUN_00240ff0();
M2C_UNK FUN_00243280();
M2C_UNK FUN_002be0b0();
extern u8 *D_0046FE44;
extern u8 *D_0047011C;
extern f32 D_0051D9A8[];

void FUN_002bf850(u8 *arg0)
{
  f32 temp_f1;
  s8 *new_var2;
  s8 *new_var;
  s8 *new_var3;
  f32 temp_f5;
  u8 *temp_s0;
  temp_s0 = D_0046FE44;
  if (((*((s16 *) (((s8 *) temp_s0) + 0x100))) == 1) && ((*((s32 *) (((s8 *) D_0047011C) + 0x1BC))) & 1))
  {
    FUN_002be0b0(*(*((s32 **) (((s8 *) arg0) + 0x25C))));
    temp_f5 = (f32) (*((s32 *) (((s8 *) arg0) + 0x298)));
    temp_f5 = temp_f5 / 99.0f;
    *((f32 *) (((s8 *) D_0047011C) + 0x1C0)) = (f32) ((*((f32 *) (((s8 *) D_0047011C) + 0x1C0))) + (0.02f * (*D_0051D9A8)));
    new_var = (s8 *) temp_s0;
    new_var3 = ((s8 *) D_0047011C) + 0x1C0;
    temp_f1 = *((f32 *) new_var3);
    new_var2 = (s8 *) temp_s0;
    if (!(temp_f1 <= 1.0f))
    {
      *((f32 *) new_var3) = 1.0f;
      *((f32 *) (new_var2 + 0x24)) = temp_f5;
    }
    else
    {
      *((f32 *) (new_var + 0x24)) = (f32) (temp_f1 * temp_f5);
    }
    if (!((*((f32 *) (new_var2 + 0x24))) <= 1.0f))
    {
      *((f32 *) (new_var2 + 0x24)) = 1.0f;
    }
    FUN_00243280(0);
    FUN_00240ff0(0, *((s8 *) (new_var + 0x39)));
    FUN_00208e50(0x400010, 1);
  }
}



