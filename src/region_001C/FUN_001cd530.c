#include "m2c_prelude.h"

s32 find_motion_factory_entry();
extern s32 D_00470570;

s32 FUN_001cd530(void *arg0, void *arg1)
{
  int new_var;
  s32 temp_a2;
  void *temp_a3;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_v0) + 8))) * 4;
  temp_a3 = (void *) (new_var + D_00470570);
  temp_a2 = *((s32 *) (((s8 *) temp_v0) + 4));
  *((s32 *) (((s8 *) arg1) + 0)) = find_motion_factory_entry(*((s32 *) (((s8 *) (*((void **) (((s8 *) ((*((s32 *) (((s8 *) temp_a3) + 0x8934))) + (temp_a2 * 0x680))) + 0xB88)))) + 4)), (*((s32 *) (((s8 *) arg1) + 0x20))) + (*((s32 *) (((s8 *) temp_v0) + 0))), temp_a2, temp_a3);
  return 1;
}


