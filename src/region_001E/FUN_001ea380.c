#include "m2c_prelude.h"

M2C_UNK FUN_0012ec10();
s32 strlen_00127ba0();
extern M2C_UNK D_004696A8[];

void FUN_001ea380(void)
{
  M2C_UNK *new_var;
  new_var = D_004696A8;
  FUN_0012ec10(((u32) (0x40 - strlen_00127ba0(&(*new_var)))) >> 1, 0xA, new_var = &(*new_var));
}


