#include "m2c_prelude.h"

s32 FUN_002a0d70();
extern void FUN_002a4860();

u32 FUN_002a48a0(void *arg0)
{
  unsigned int new_var2;
  s8 *new_var;
  new_var = (s8 *) arg0;
  FUN_002a0d70();
  *((void **) (new_var + 0x10)) = (void *) (&FUN_002a4860);
  if (FUN_002a0d70() == 0)
  {
    *((void **) (new_var + 0x10)) = (void *) 0;
    return 1;
  }
  if (new_var)
  {
    return new_var2 = 3;
  }
  else
  {
    return 3;
  }
}


