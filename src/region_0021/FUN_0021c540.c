#include "m2c_prelude.h"

extern void *D_0046FDFC;

void FUN_0021c540(f32 fparg0, f32 fparg1, f32 fparg2)
{
  s8 *new_var;
  new_var = (s8 *) D_0046FDFC;
  *((f32 *) (new_var + 0xE20)) = fparg0;
  new_var = new_var;
  *((f32 *) (new_var + 0xE24)) = fparg1;
  *((f32 *) (new_var + 0xE28)) = fparg2;
}

