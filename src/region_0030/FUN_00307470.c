#include "m2c_prelude.h"

M2C_UNK FUN_002bd660();
s32 register_tcb();
M2C_UNK set_global_flag_004705F8();
extern s32 D_00470984;
extern u8 D_0046F9F8[];
extern void FUN_00307380();

void FUN_00307470(void)
{
  set_global_flag_004705F8();
  D_00470984 = register_tcb(&FUN_00307380, 0, 0xA000, 2, 0x80000, D_0046F9F8);
  FUN_002bd660(0xB000, 0x80000);
}

