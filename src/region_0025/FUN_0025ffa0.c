#include "m2c_prelude.h"

s32 FUN_0020ae80();
void * FUN_0020f6d0();
extern s32 D_00470570;

s32 FUN_0025ffa0(void *arg0, void *arg1)
{
  s32 new_var3[2];
  s8 *new_var2;
  int new_var;
  void *temp_a0;
  void *temp_s0_2;
  void *temp_s2;
  temp_a0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var3[0] = *((s32 *) (((s8 *) temp_a0) + 4));
  new_var2 = (s8 *) temp_a0;
  new_var3[1] = *((s32 *) (new_var2 + 0));
  new_var = (*((s32 *) (((s8 *) temp_a0) + 8))) * 4;
  temp_s2 = *((void **) (((s8 *) (new_var + D_00470570)) + 0x8934));
  temp_s0_2 = FUN_0020f6d0(*((s32 *) (new_var2 + 0xC)));
  *((s32 *) (((s8 *) temp_s0_2) + 0x94)) = FUN_0020ae80(*((s32 *) (((s8 *) temp_s2) + 0x1350)), new_var3[0], new_var3[1]);
  return 1;
}


