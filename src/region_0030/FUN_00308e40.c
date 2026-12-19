#include "m2c_prelude.h"

s64 FUN_0027dab0();
extern void FUN_00308eb0();

void FUN_00308e40(void *arg0)
{
  u8 *new_var2;
  void *var_v1;
  u8 *new_var;
  void *temp_s1;
  temp_s1 = ((u8 *) arg0) + 0x30;
  if ((((s64) (FUN_0027dab0(*((s32 *) (((s8 *) arg0) + 0x30))) << 0x38)) >> 0x38) == 4)
  {
    ;
    var_v1 = &FUN_00308eb0;
    new_var2 = (new_var = (u8 *) (((s8 *) temp_s1) + 0xD));
    *((s8 *) (((s8 *) (((unsigned int) (*new_var2)) + (*((s32 *) (((s8 *) temp_s1) + 8))))) + 0x11)) = 0;
    if ((&FUN_00308eb0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    } else {
      var_v1 = &FUN_00308eb0;
    }
    *((void **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}




