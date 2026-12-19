#include "m2c_prelude.h"

M2C_UNK FUN_0020f4d0();
extern s32 D_00470570;

s32 FUN_0025fc90(void *arg0, void *arg1)
{
  volatile u8 sp10[0xB0];
  void *temp_v0;
  s32 temp_a1;
  s32 temp_a2;
  s32 temp_a3;
  s32 temp_v1;
  int new_var;
  s32 value;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  temp_a1 = *((s32 *) (((s8 *) temp_v0) + 8));
  temp_a3 = *((s32 *) (((s8 *) temp_v0) + 4));
  temp_a2 = *((s32 *) (((s8 *) temp_v0) + 0));
  value = *((s32 *) (((s8 *) temp_v0) + 0xC));
  new_var = temp_a1 * 4;
  temp_v1 = *((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934));
  *((volatile s16 *) (sp10 + 0x90)) = (s16) value;
  *((volatile s32 *) (sp10 + 0x6C)) = temp_v1;
  *((volatile s16 *) (sp10 + 0x9C)) = (s16) temp_a3;
  *((volatile s16 *) (sp10 + 0xA8)) = (s16) temp_a2;
  FUN_0020f4d0((void *) sp10, new_var, temp_a2, temp_a3);
  return 1;
}

