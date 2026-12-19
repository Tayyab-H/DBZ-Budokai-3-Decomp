#include "m2c_prelude.h"

M2C_UNK FUN_001f0830();
M2C_UNK begin_fade_decrement();
extern void *D_00470950;
extern void FUN_002e9ca0();

void FUN_002e9d20(void)
{
  void *new_var;
  void *var_v0;
  var_v0 = &FUN_002e9ca0;
  new_var = D_00470950;
  if ((&FUN_002e9ca0) == ((void *) 0))
  {
    var_v0 = (void *) 0;
  }
  *((M2C_UNK **) (((s8 *) new_var) + 0x1C)) = var_v0;
  begin_fade_decrement(-1, 0);
  FUN_001f0830(1, 0);
}


