#include "m2c_prelude.h"

M2C_UNK FUN_0020d780();
extern M2C_UNK D_0046A414[];

void FUN_0021adb0(void *arg0)
{
  s32 sp20[4];
  s8 *new_var;
  new_var = (s8 *) arg0;
  FUN_0020d780(&sp20);
  *((s16 *) (new_var + 0x16)) = 2;
  *((s16 *) (new_var + 0x14)) = 0;
  ((void (*)(void *))(*(void **)D_0046A414))(arg0);
  *((M2C_UNK **) (new_var + 4)) = &sp20;
  *((s16 *) (new_var + 0x16)) = 1;
  *((s16 *) (new_var + 0x14)) = 0;
}

