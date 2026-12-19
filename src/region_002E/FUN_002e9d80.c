#include "m2c_prelude.h"

M2C_UNK FUN_002e3f60();
M2C_UNK FUN_002e3f80();
M2C_UNK begin_fade_increment_with_callbacks();
extern M2C_UNK D_002E9D70[];
extern void *D_00470950;
extern void FUN_002e9d20();

void FUN_002e9d80(void)
{
  s8 *new_var2;
  M2C_UNK *var_v0;
  s8 *new_var;
  FUN_002e3f80(0x1000, 0);
  FUN_002e3f60(7, -1, 0);
  var_v0 = (void *) D_002E9D70;
  new_var2 = (s8 *) D_00470950;
  new_var = new_var2;
  if ((&D_002E9D70) == ((void *) 0))
  {
    var_v0 = (void *) 0;
  }
  *((M2C_UNK **) (new_var + 0x1C)) = var_v0;
  begin_fade_increment_with_callbacks(-1, &FUN_002e9d20, 0);
}


