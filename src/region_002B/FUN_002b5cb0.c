#include "m2c_prelude.h"

M2C_UNK FUN_002b5460();
M2C_UNK FUN_002b5620();
M2C_UNK FUN_002b58a0();
extern void *D_00470908;
extern void FUN_002b5b30();

void FUN_002b5cb0(void *arg0)
{
  void (*var_v1)();
  s32 temp_s0;
  void *temp_s1;
  temp_s0 = *((s32 *) (((s8 *) arg0) + 0x30));
  temp_s1 = D_00470908;
  FUN_002b58a0(temp_s0);
  FUN_002b5620(temp_s0);
  FUN_002b5460();
  var_v1 = &FUN_002b5b30;
  *((s32 *) (((s8 *) temp_s1) + 0x28)) = (temp_s0 = 1);
  if ((&FUN_002b5b30) == ((void *) 0))
  {
    var_v1 = (void *) 0;
  }
  *((void (**)()) (((s8 *) arg0) + 0x1C)) = var_v1;
}

