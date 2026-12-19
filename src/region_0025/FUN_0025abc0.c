#include "m2c_prelude.h"

M2C_UNK FUN_00226030();
extern void *D_00470570;

s32 FUN_0025abc0(void *arg0, void *arg1)
{
  s32 new_var2[3];
  unsigned int new_var;
  new_var2[0] = *((s32 *) (((s8 *) (*((void **) (((s8 *) D_00470570) + 0x8934)))) + 0x1350));
  new_var2[1] = (new_var = *(*((s32 **) (((s8 *) arg1) + 0x2C))));
  if (new_var2[1] > 0)
  {
    FUN_00226030(0x31, &new_var2[0]);
  }
  return 1;
}



