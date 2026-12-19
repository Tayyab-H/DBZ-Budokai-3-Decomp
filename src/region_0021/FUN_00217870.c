#include "m2c_prelude.h"

M2C_UNK FUN_0020d780();
extern void *D_00469CC4[];

void FUN_00217870(void *arg0)
{
  M2C_UNK sp20[4];
  FUN_0020d780(sp20);
  *((M2C_UNK **) (((s8 *) arg0) + 4)) = sp20;
  *((s16 *) (((s8 *) arg0) + 0x20)) = 11;
  *((s16 *) (((s8 *) arg0) + 0x22)) = 0;
  *((s16 *) (((s8 *) arg0) + 0x24)) = 0;
  ((void (*)(void *))(*(void **)D_00469CC4))(arg0);
}

