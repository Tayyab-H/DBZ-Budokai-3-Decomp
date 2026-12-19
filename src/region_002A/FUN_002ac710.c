#include "m2c_prelude.h"
extern f32 D_00459398[], D_004593A8[], D_004593B8[];
extern u8 D_005BC440[];
s32 FUN_002ac710(s32 **arg0)
{
  f32 values[4];
  u8 *entry;
  u8 *dst;
  u8 *src;
  u8 *new_var;
  entry = D_005BC440 + ((*(*arg0)) * 0x90);
  values[0] = D_00459398[0];
  values[1] = D_004593A8[0];
  values[2] = D_004593B8[0];
  values[3] = 0;
  new_var = (u8 *) values;
  src = new_var;
  dst = (*((u8 * volatile *) (entry + 8))) + 0x10;
  /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  src = entry + 0x20;
  entry = *((u8 * volatile *) (entry + 8));
  entry = entry + 0x20;
  dst = entry;
  /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  return 0;
}

