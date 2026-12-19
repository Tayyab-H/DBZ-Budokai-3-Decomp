#include "m2c_prelude.h"

M2C_UNK FUN_0020d780();
extern M2C_UNK D_00469CC0[];
extern M2C_UNK D_00469CC4[];

void FUN_00217c50(void *arg0)
{
  s8 *new_var;
  M2C_UNK sp20[4];
  FUN_0020d780(sp20);
  new_var = (s8 *) arg0;
  *((M2C_UNK **) (new_var + 4)) = sp20;
  *((s16 *) (new_var + 0x20)) = 1;
  *((s16 *) (((s8 *) arg0) + 0x22)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x24)) = 0;
  ((void (*)(void *))(*(void **)D_00469CC4))(arg0);
  *((s16 *) (new_var + 0x20)) = 2;
  ((void (*)(void *))(*(void **)D_00469CC0))(arg0);
}
