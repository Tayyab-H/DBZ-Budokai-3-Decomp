#include "m2c_prelude.h"

void FUN_002e6dc0(void *arg0, f32 arg1);
extern f32 D_004703BC;
extern void FUN_002e78e0();

void FUN_002e7960(void *arg0)
{
  void *var_v1;
  void *temp_s0;
  s8 *new_var;
  f32 temp_f1;
  temp_s0 = ((u8 *) arg0) + 0x30;
  FUN_002e6dc0(temp_s0, (50.0f - (*((f32 *) (((s8 *) arg0) + 0x34)))) / 50.0f);
  new_var = (s8 *) temp_s0;
  temp_f1 = (*((f32 *) (new_var + 4))) - D_004703BC;
  *((f32 *) (new_var + 4)) = temp_f1;
  if (temp_f1 < 0.0f)
  {
    *((f32 *) ((s8 *) temp_s0 + 4)) = 120.0f;
    if ((&FUN_002e78e0) == (void *) 0)
    {
      var_v1 = (void *) 0;
    }
    else
    {
      var_v1 = (void *) FUN_002e78e0;
    }
    *((void **) ((s8 *) arg0 + 0x1C)) = var_v1;
  }
}
