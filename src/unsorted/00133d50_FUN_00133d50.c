#include "m2c_prelude.h"

extern volatile f32 D_0046FD30;
extern volatile f32 D_00470258;

void FUN_00133d50(f32 fparg0, f32 fparg1)
{
  D_00470258 = 255.0f - fparg0;
  D_0046FD30 = 255.0f - fparg1;
}

