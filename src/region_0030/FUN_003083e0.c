#include "m2c_prelude.h"

M2C_UNK FUN_003077e0();
extern u8 D_003081F0[];
extern f32 D_004703BC;

void FUN_003083e0(void *arg0)
{
  u8 *var_v1;
  f32 temp_f1;
  s8 *new_var;
  void *temp_s0;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x30));
  FUN_003077e0(temp_s0);
  temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x40))) - D_004703BC;
  new_var = (s8 *) temp_s0;
  *((f32 *) (new_var + 0x40)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    var_v1 = D_003081F0;
    if (D_003081F0 == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((u8 **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}


