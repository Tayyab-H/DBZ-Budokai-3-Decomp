#include "m2c_prelude.h"

M2C_UNK set_sofdec_playback_path();
extern M2C_UNK D_0046FBB0[];
extern f32 D_004703BC;
extern void FUN_0030e170();

void FUN_0030e220(void *arg0)
{
  M2C_UNK *var_v1;
  s32 *new_var;
  f32 temp_f1;
  temp_f1 = (*((f32 *) (((s8 *) arg0) + 0x38))) + D_004703BC;
  *((f32 *) (((s8 *) arg0) + 0x38)) = temp_f1;
  new_var = (s32 *) (((s8 *) arg0) + 0x30);
  if (!(temp_f1 < 77.0f))
  {
    set_sofdec_playback_path(*new_var, &D_0046FBB0, 1);
    var_v1 = (M2C_UNK *) (&FUN_0030e170);
    if (var_v1 == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}


