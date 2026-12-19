#include "m2c_prelude.h"

s32 FUN_0020ad30();
s32 FUN_0020b020();
void * FUN_0020f6d0();
extern s32 D_00470570;

s32 FUN_0025ff00(void *arg0, void *arg1)
{
  s32 temp_s1;
  int new_var2;
  s32 temp_s0;
  void *temp_a0;
  void *temp_s2;
  s8 *new_var;
  void *temp_s3;
  void *new_var3;
  temp_a0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_s1 = *((s32 *) (((s8 *) temp_a0) + 4));
  new_var2 = (*((s32 *) (((s8 *) temp_a0) + 8))) * 4;
  temp_s0 = *((s32 *) (((s8 *) temp_a0) + 0));
  temp_s3 = *((void **) (((s8 *) (new_var2 + D_00470570)) + 0x8934));
  new_var = (s8 *) temp_s3;
  new_var = new_var + 0x1350;
  new_var3 = FUN_0020f6d0(*((s32 *) (((s8 *) temp_a0) + 0xC)));
  temp_s2 = new_var3;
  *((s32 *) (((s8 *) temp_s2) + 0x88)) = FUN_0020b020(*((s32 *) new_var), temp_s1, temp_s0);
  *((s32 *) (((s8 *) temp_s2) + 0x20E4)) = FUN_0020ad30(*((s32 *) new_var), temp_s1, temp_s0);
  return 1;
}


