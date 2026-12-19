#include "m2c_prelude.h"

s32 FUN_00245c50();
extern s32 D_00470570;

s32 FUN_0025fbc0(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = FUN_00245c50(*((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934)));
  return 1;
}



