#include "m2c_prelude.h"

M2C_UNK FUN_002eb560();
extern void *D_00470570;
extern void *D_0047091C;

void FUN_002cc710(void)
{
  void *new_var;
  void *new_var3;
  s8 *new_var2;
  new_var3 = D_0047091C;
  new_var = D_00470570;
  new_var2 = (s8 *) new_var3;
  if (new_var3 != ((void *) 0))
  {
    *((void **) (new_var2 + 0)) = (void *) (((u8 *) new_var) + 0x830);
    *((s32 *) (new_var2 + 4)) = (s32) (*((s8 *) (((s8 *) new_var) + 0x8AB6)));
    *((s32 *) (new_var2 + 8)) = -1;
    FUN_002eb560(new_var3, new_var);
  }
}

