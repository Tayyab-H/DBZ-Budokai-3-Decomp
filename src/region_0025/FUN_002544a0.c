#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_002544a0 (.L002545C8). */

s32 FUN_0021c460();

void FUN_002544a0(u8 *arg0, s32 arg1)
{
  f32 new_var3;
  f32 temp_f3;
  f32 temp_f2;
  f32 var_f3;
  s8 *new_var;
  f32 new_var2;
  s32 temp_v0;
  temp_v0 = FUN_0021c460(arg1);
  if (arg0 != ((void *) 0))
  {
    f32 temp_f1;
    new_var = (s8 *) arg0;
    switch (temp_v0)
    {
      case -1:
        *((s32 *) (new_var + 0x44)) = 0x43200000;
        *((s32 *) (new_var + 0x4C)) = 0x43380000;
        *((f32 *) (new_var + 0x40)) = 48.0f;
        *((f32 *) (new_var + 0x48)) = 96.0f;
        break;

      case 0:
        *((s32 *) (new_var + 0x44)) = 0x43080000;
        *((s32 *) (new_var + 0x4C)) = 0x43200000;
        *((f32 *) (new_var + 0x40)) = 0.0f;
        *((f32 *) (new_var + 0x48)) = 40.0f;
        break;

      case 1:
        *((s32 *) (new_var + 0x44)) = 0x43200000;
        *((s32 *) (new_var + 0x4C)) = 0x43380000;
        *((f32 *) (new_var + 0x40)) = 0.0f;
        *((f32 *) (new_var + 0x48)) = 48.0f;
        break;

    }

    temp_f2 = *((f32 *) (new_var + 0x40));
    temp_f1 = *((f32 *) (new_var + 0x48));
    var_f3 = temp_f1 - temp_f2;
    var_f3 = (var_f3 < 0.0f) ? ((-temp_f1) - temp_f2) : var_f3;
    new_var2 = *((f32 *) (new_var + 0x30));
    if (new_var2 == 0.0f)
    {
      *((f32 *) (new_var + 0x38)) = var_f3;
      return;
    }
    if ((*((f32 *) (new_var + 0x38))) == 0.0f)
    {
      *((f32 *) (new_var + 0x30)) = (f32) (-var_f3);
      return;
    }
    temp_f3 = var_f3;
    temp_f3 = temp_f3 * 0.5f;
    *((f32 *) (new_var + 0x30)) = (f32) (-temp_f3);
    *((f32 *) (new_var + 0x38)) = temp_f3;
  }
}


