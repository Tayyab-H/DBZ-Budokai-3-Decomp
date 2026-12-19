
#include "m2c_prelude.h"

extern f32 D_0047001C;
extern f32 D_004703BC;
extern u8 *D_004707FC;
extern void FUN_00271580();
extern void FUN_00271af0();

void FUN_00271a70(u8 *arg0)
{
  M2C_UNK *var_v1;
  M2C_UNK *var_v1_2;
  s32 temp_v1;
  u8 *temp_t0;
  temp_v1 = (*((s32 *) (((s8 *) arg0) + 0x30))) + 1;
  *((s32 *) (((s8 *) arg0) + 0x30)) = temp_v1;
  temp_t0 = arg0 + 0x30;
  if (!((((f32) (temp_v1 + 1)) * D_004703BC) < D_0047001C))
  {
    *((s32 *) (((s8 *) D_004707FC) + 0x4C)) = (s32) ((*((s32 *) (((s8 *) D_004707FC) + 0x4C))) + (*((s32 *) (((s8 *) temp_t0) + 4))));
    *((s32 *) (((s8 *) temp_t0) + 4)) = 0;
    if ((&FUN_00271af0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    else
    {
      var_v1 = &FUN_00271af0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
    temp_t0 = *((u8 **) (((s8 *) D_004707FC) + 0x1C));
    if ((&FUN_00271580) == ((void *) 0))
    {
      var_v1_2 = (void *) 0;
    }
    else
    {
      var_v1_2 = &FUN_00271580;
    }
    *((M2C_UNK **) (((s8 *) temp_t0) + 0x1C)) = var_v1_2;
  }
}
