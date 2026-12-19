#include "m2c_prelude.h"

M2C_UNK FUN_002bd510();
M2C_UNK FUN_002bfc00();
M2C_UNK retire_tcb_record();
extern s32 D_00470960;

void FUN_002ecac0(void)
{
  s32 pad[12];
  if (D_00470960 != 0)
  {
    retire_tcb_record(D_00470960);
    D_00470960 = 0;
  }
  FUN_002bd510();
  pad[5] = 1;
  pad[4] = 2;
  FUN_002bfc00(&pad[0]);
}


