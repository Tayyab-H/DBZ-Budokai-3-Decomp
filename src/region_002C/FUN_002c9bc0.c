#include "m2c_prelude.h"

extern void *D_004563D0[];
extern u8 *D_00470130;

void FUN_002c9bc0(u8 *arg0)
{
  M2C_UNK (*temp_a1)(u8 *, M2C_UNK);
  u8 *temp_s0;
  u8 *new_var;
  s8 *new_var2;
  new_var = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_s0 = *((u8 **) ((new_var2 = (s8 *) arg0) + 0x30));
  temp_a1 = (M2C_UNK (*)(u8 *, M2C_UNK)) D_004563D0[*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0)))) + 0x84))];
  if ((*((s16 *) (((s8 *) new_var) + 0x3A))) != 0)
  {
    temp_a1(new_var, (M2C_UNK) temp_a1);
  }
  *((s16 *) (((s8 *) temp_s0) + 0x3A)) = 0;
  *((s16 *) (((s8 *) D_00470130) + 0x4D86)) = (s16) ((*((s16 *) (((s8 *) D_00470130) + 0x4D86))) & (~0x800));
  *((s16 *) (((s8 *) D_00470130) + 0x4D86)) = (s16) ((*((s16 *) (((s8 *) D_00470130) + 0x4D86))) & (~0x400));
}


