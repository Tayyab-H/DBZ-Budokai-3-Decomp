#include "m2c_prelude.h"

extern void *D_00470570;
extern void *D_0047091C;

s32 FUN_002caed0(void)
{
  void *new_var;
  s8 *new_var2;
  new_var = D_0047091C;
  new_var2 = ((s8 *) new_var) + 0x20;
  if ((*((s16 *) (((s8 *) (*((void **) (((s8 *) D_0047091C) + 0)))) + 0xCAC))) == 4)
  {
    *((s32 *) (((s8 *) D_0047091C) + 0x20)) = (s32) (((f32) (*((s32 *) (((s8 *) D_0047091C) + 0x20)))) + (*((f32 *) (((s8 *) D_00470570) + 0x88F0))));
  }
  if (!(((f32) (*((s32 *) new_var2))) < 120.0f))
  {
    return 1;
  }
  return 0;
}

