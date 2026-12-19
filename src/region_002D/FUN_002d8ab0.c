#include "m2c_prelude.h"

M2C_UNK FUN_002d2e50();
M2C_UNK FUN_002d84c0();
extern u8 *D_00470934;
extern u16 D_00492FCC[];
extern u16 D_00493084[];
extern void FUN_002d8890();

void FUN_002d8ab0(void)
{
  u8 *temp_s0;
  temp_s0 = D_00470934;
  FUN_002d84c0();
  FUN_002d2e50(0);
  if (((*D_00492FCC) | (*D_00493084)) != 0)
  {
    *((void (**)(void)) (((u8 *) temp_s0) + 0x36C)) = FUN_002d8890;
  }
}


