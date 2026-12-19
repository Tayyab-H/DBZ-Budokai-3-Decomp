#include "m2c_prelude.h"

extern u8 *D_00470570;
extern u8 *D_0047091C;

s32 FUN_002cb250(void)
{
  u8 *temp_a0;
  s8 *new_var;
  u8 *temp_a1;
  new_var = ((s8 *) D_0047091C) + 0x20;
  temp_a0 = *((u8 **) (((s8 *) D_0047091C) + 0));
  temp_a1 = D_0047091C + 0x20;
  if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) D_0047091C) + 0)))) + 0xCAC))) == 9)
  {
    *((f32 *) new_var) = (f32) ((*((f32 *) new_var)) + (*((f32 *) (((s8 *) D_00470570) + 0x88F0))));
  }
  if ((*((s16 *) (((s8 *) temp_a0) + 0xCAC))) == 0xB)
  {
    *((f32 *) (((s8 *) temp_a1) + 4)) = (f32) ((*((f32 *) (((s8 *) temp_a1) + 4))) + (*((f32 *) (((s8 *) D_00470570) + 0x88F0))));
  }
  if ((!((*((f32 *) new_var)) < 30.0f)) && (!((*((f32 *) (((s8 *) temp_a1) + 4))) < 30.0f)))
  {
    return 1;
  }
  return 0;
}

