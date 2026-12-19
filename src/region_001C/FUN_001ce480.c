#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001ce480(u8 *arg0, u8 *arg1)
{
  int new_var2;
  f32 new_var;
  u8 *temp_a2;
  u8 *temp_v1;
  temp_a2 = *((u8 **) (((s8 *) arg1) + 0x2C));
  new_var2 = (*((s32 *) (((s8 *) temp_a2) + 0xC))) * 4;
  temp_v1 = (unsigned char *) ((*((s32 *) (((s8 *) (new_var2 + D_00470570)) + 0x8934))) + ((*((s32 *) (((s8 *) temp_a2) + 8))) * 0x680));
  new_var = (f32) (*((f32 *) (((s8 *) temp_a2) + 0)));
  *((f32 *) (((s8 *) temp_v1) + 0xCA4)) = (f32) (*((f32 *) (((s8 *) temp_a2) + 4)));
  *((f32 *) (((s8 *) temp_v1) + 0xCA8)) = new_var;
  return 1;
}

