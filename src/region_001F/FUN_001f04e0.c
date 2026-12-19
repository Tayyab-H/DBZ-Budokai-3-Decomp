#include "m2c_prelude.h"

extern s64 D_00511440[];

void FUN_001f04e0(s32 arg0)
{
  long long new_var;
  new_var = 1 << arg0;
  *D_00511440 &= ~new_var;
}


