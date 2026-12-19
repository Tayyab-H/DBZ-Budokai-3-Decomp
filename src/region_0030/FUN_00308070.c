#include "m2c_prelude.h"

u8 *FUN_002f0570(s16 arg0);
M2C_UNK FUN_003077e0();
M2C_UNK FUN_00307af0();
void sample_render_track_c_from_segment_chain(s32, f32 *, s32, f32);
extern f32 D_004703BC;
extern s16 D_005C4136[100];
extern void FUN_00307f10();

void FUN_00308070(void *arg0)
{
  M2C_UNK **new_var2;
  f32 new_var[8];
  M2C_UNK *var_v1;
  f32 temp_f1;
  void *temp_s1;
  temp_s1 = *((void **) (((s8 *) arg0) + 0x30));
  FUN_003077e0(temp_s1);
  temp_f1 = (*((f32 *) (((s8 *) temp_s1) + 0x40))) - D_004703BC;
  *((f32 *) (((s8 *) temp_s1) + 0x40)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((u8 **) (((s8 *) temp_s1) + 0x10)) = FUN_002f0570(D_005C4136[0]);
    sample_render_track_c_from_segment_chain(*((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) temp_s1) + 0)))) + 0x1C)))) + 0x24)), &new_var[0], -1, 0.0f);
    *((f32 *) (((s8 *) temp_s1) + 0x34)) = new_var[0];
    *((f32 *) (((s8 *) temp_s1) + 0x38)) = new_var[1];
    *((s32 *) (((s8 *) temp_s1) + 0x3C)) = 0x42700000;
    FUN_00307af0(temp_s1);
    var_v1 = (M2C_UNK *) FUN_00307f10;
    if (((void *) FUN_00307f10) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *(M2C_UNK **)(((s8 *) arg0) + 0x1C) = var_v1;
  }
}

