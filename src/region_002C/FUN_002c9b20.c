#include "m2c_prelude.h"

M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
extern M2C_UNK D_004563D0[];
extern u8 *D_0047011C;
extern u8 *D_00470130;

void FUN_002c9b20(u8 *arg0)
{
  M2C_UNK (*temp_s1)(u8 *);
  s32 temp_a1;
  s8 *new_var;
  u8 *temp_s0;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x30));
  new_var = (s8 *) temp_s0;
  temp_a1 = (*((s16 *) (((s8 *) (*((u8 **) (new_var + 0)))) + 0x84))) * 4;
  temp_s1 = (M2C_UNK (*)(u8 *)) (*((u8 **) (((u8 *) (&(*D_004563D0))) + temp_a1)));
  if ((*((s16 *) (new_var + 0x3A))) != 0)
  {
    push_vu_register_state(*((s32 *) (((s8 *) D_0047011C) + 0x1A0)), temp_a1);
    temp_s1(temp_s0);
    pop_vu_register_states(1);
  }
  *((s16 *) (new_var + 0x3A)) = 0;
  *((s16 *) (((s8 *) D_00470130) + 0x4D86)) = (s16) ((*((s16 *) (((s8 *) D_00470130) + 0x4D86))) & (~0x800));
  *((s16 *) (((s8 *) D_00470130) + 0x4D86)) = (s16) ((*((s16 *) (((s8 *) D_00470130) + 0x4D86))) & (~0x400));
}


