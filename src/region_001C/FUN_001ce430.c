#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001ce430(void *arg0, void *arg1)
{
  f32 new_var5;
  int new_var2;
  f32 new_var4;
  f32 new_var3;
  f32 new_var;
  void *temp_a1;
  void *temp_v1;
  void *a1 = arg1;
  temp_a1 = *((void **) (((s8 *) a1) + 0x2C));
  new_var2 = (*((s32 *) (((s8 *) temp_a1) + 0x14))) * 4;
  temp_v1 = *((void **) (((s8 *) (new_var2 + D_00470570)) + 0x8934));
  new_var5 = (f32) (*((f32 *) (((s8 *) temp_a1) + 0)));
  new_var4 = (f32) (*((f32 *) (((s8 *) temp_a1) + 4)));
  new_var3 = (f32) (*((f32 *) (((s8 *) temp_a1) + 8)));
  new_var = (f32) (*((f32 *) (((s8 *) temp_a1) + 0xC)));
  *((f32 *) (((s8 *) temp_v1) + 0x19F4)) = (f32) (*((f32 *) (((s8 *) temp_a1) + 0x10)));
  *((f32 *) (((s8 *) temp_v1) + 0x19F8)) = new_var;
  *((f32 *) (((s8 *) temp_v1) + 0x19FC)) = new_var3;
  *((f32 *) (((s8 *) temp_v1) + 0x1A00)) = new_var4;
  *((f32 *) (((s8 *) temp_v1) + 0x1A04)) = new_var5;
  return 1;
}



