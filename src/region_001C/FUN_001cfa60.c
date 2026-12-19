#include "m2c_prelude.h"

extern M2C_UNK D_001CFA00[];
extern u8 *D_00470570;

s32 FUN_001cfa60(u8 *arg0, u8 *arg1)
{
  s8 *new_var;
  new_var = (s8 *) D_00470570;
  *((s32 *) (((s8 *) arg0) + 0x24)) = (s32) (*(*((s32 **) (((s8 *) arg1) + 0x2C))));
  *((f32 *) (((s8 *) arg0) + 0x2C)) = (f32) (*((f32 *) (new_var + 0x8914)));
  *((M2C_UNK **) (((s8 *) arg0) + 0x10)) = &(*D_001CFA00);
  return 3;
}

