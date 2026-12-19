#include "m2c_prelude.h"

extern u8 D_005BCD20[];

s32 FUN_002af880(s32 **arg0, u8 *arg1)
{
  u8 *temp_a0;
  u8 *temp_t2;
  s32 new_var;
  s32 new_var2;
  temp_t2 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_a0 = ((*((s32 *) (((s8 *) temp_t2) + 0xC))) * 0x28) + ((&(*D_005BCD20)) + ((*(*arg0)) * 0xA0));
  new_var = (s32) (*((s32 *) (((s8 *) temp_t2) + 4)));
  new_var2 = *((s32 *) (((s8 *) temp_t2) + 0));
  *((s32 *) (((s8 *) temp_a0) + 0x18)) = (s32) (*((s32 *) (((s8 *) temp_t2) + 8)));
  *((s32 *) (((s8 *) temp_a0) + 0x10)) = new_var;
  *((s32 *) (((s8 *) temp_a0) + 0x14)) = (s32) new_var2;
  return 1;
}

