#include "m2c_prelude.h"

extern u8 *D_00470570;

s32 FUN_001ce740(void *arg0, u8 *arg1)
{
  u8 *params;
  u8 *dest;
  int new_var;
  f32 angle;
  s32 value;
  s32 flag;
  s32 index;
  params = *((u8 **) (arg1 + 0x2C));
  angle = *((f32 *) (params + 0));
  value = *((s32 *) (params + 4));
  flag = *((s32 *) (params + 8));
  index = *((s32 *) (params + 12));
  new_var = index * 4;
  dest = *((u8 **) (((u8 *) (new_var + ((s32) D_00470570))) + 0x8934));
  *((s8 *) (dest + 0x1A5E)) = flag;
  *((s8 *) (dest + 0x1A64)) = (~flag) != 0;
  *((s16 *) (dest + 0x1A66)) = value;
  *((f32 *) (dest + 0x1A68)) = *((f32 *) (D_00470570 + 0x88F0));
  *((s32 *) (dest + 0x1A60)) = (s32) (65536.0f * (angle / 360.0f));
  return 1;
}

