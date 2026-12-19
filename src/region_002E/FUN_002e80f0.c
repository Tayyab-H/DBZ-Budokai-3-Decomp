#include "m2c_prelude.h"

void FUN_002e7400(void *arg0, f32 arg1);
M2C_UNK stop_sofdec_playback_slot();
extern f32 D_004703BC;
extern void FUN_002e8060();

void FUN_002e80f0(void *arg0)
{
  M2C_UNK *var_v1;
  f32 temp_f1;
  f32 var_f12;
  void *temp_s1;
  temp_s1 = ((u8 *) arg0) + 0x30;
  var_f12 = 1.0f;
  if ((*((s32 *) (((s8 *) arg0) + 0x38))) == 1)
  {
    var_f12 = (*((f32 *) (((s8 *) temp_s1) + 4))) / 50.0f;
  }
  FUN_002e7400(temp_s1, var_f12);
  temp_f1 = (*((f32 *) (((s8 *) temp_s1) + 4))) - D_004703BC;
  *((f32 *) (((s8 *) temp_s1) + 4)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    stop_sofdec_playback_slot(*((s32 *) (((s8 *) temp_s1) + 0xC)));
    var_v1 = (M2C_UNK *) FUN_002e8060;
    if (FUN_002e8060 == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}

