#include "m2c_prelude.h"

extern volatile s32 D_004704F8;
extern volatile s32 D_004704FC;
extern s32 D_00470558;
extern void (* volatile D_00470560)(s32, s32, s32);

void FUN_001a2d40(s32 arg0, s32 arg1)
{
  s32 state;
  if (arg1 == D_00470558)
  {
    D_004704F8 = 2;
  }
  else
  {
    D_004704F8 = 3;
  }
  D_004704FC = arg1;
  state = D_004704F8;
  if ((state == 2) && (D_00470560 != 0))
  {
    D_00470560(arg0, arg1, state);
  }
  else
  {
    D_00470560 = 0;
  }
}

