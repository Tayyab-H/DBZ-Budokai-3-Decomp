#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cbd90(void *arg0, void *arg1)
{
  u32 temp_a1;
  int new_var2;
  unsigned int new_var;
  void *temp_v1;
  void *temp_v1_2;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = *((s32 *) (((s8 *) temp_v1) + 0));
  temp_a1 = (*((s32 *) (((s8 *) temp_v1) + 4))) * 4;
  temp_v1_2 = *((void **) (((s8 *) (temp_a1 + D_00470570)) + 0x8934));
  temp_a1 = *((s8 *) (((s8 *) temp_v1_2) + 0xCC4));
  if ((*((s8 *) (((s8 *) temp_v1_2) + 0xCC4))) > 0)
  {
    *((s32 *) (((s8 *) ((temp_a1 * 8) + (*(*((s32 **) (((s8 *) temp_v1_2) + (new_var2 = 0xB88))))))) + 8)) = (s32) (-((new_var != 0) ^ 1));
  }
  return 1;
}

