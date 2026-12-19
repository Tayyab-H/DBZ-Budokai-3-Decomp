#include "m2c_prelude.h"

extern f32 D_004703BC;
extern void FUN_00300550();

void FUN_003004b0(u8 *arg0)
{
  M2C_UNK *var_v1;
  f32 temp_f1;
  s8 *new_var;
  u8 *temp_a2;
  u8 *temp_v1;
  f32 *p;
  temp_v1 = *((u8 **) (((s8 *) arg0) + 0x48));
  temp_a2 = arg0 + 0x30;
  *((f32 *) (((s8 *) temp_v1) + 0x10)) = (f32) ((*((f32 *) (((s8 *) temp_v1) + 0x10))) - (*((f32 *) (((s8 *) arg0) + 0x40))));
  temp_v1 = *((u8 **) (((s8 *) arg0) + 0x48));
  temp_f1 = *((f32 *) (((s8 *) arg0) + 0x3C));
  p = (f32 *) (temp_v1 + 0x10);
  if ((*p) < temp_f1)
  {
    *p = temp_f1;
    new_var = (s8 *) temp_a2;
    *((f32 *) (new_var + 0x10)) = (f32) (5.0f * D_004703BC);
    *((s32 *) (new_var + 0x14)) = 1;
    if (!((*((f32 *) (((s8 *) (*((u8 **) (new_var + 0x18)))) + 0xC))) <= (*((f32 *) (new_var + 8)))))
    {
      *((s32 *) (new_var + 0x14)) = (s32) (-(*((s32 *) (new_var + 0x14))));
      *((f32 *) (new_var + 0x10)) = (f32) (-(*((f32 *) (new_var + 0x10))));
    }
    var_v1 = (M2C_UNK *) (&FUN_00300550);
    *((M2C_UNK **)(arg0 + 0x1C)) = var_v1 == 0 ? 0 : var_v1;
  }
}


