#include "m2c_prelude.h"

extern volatile s32 D_004704F8;
extern volatile s32 D_004704FC;
extern void (* volatile D_00470560)(s32, s32, s32);

void FUN_001a2b10(s32 arg0, s32 arg1)
{
  s32 current;
  if (arg1 == 0)
  {
    D_004704F8 = 2;
  }
  else
  {
    D_004704F8 = 3;
  }
  D_004704FC = arg1;
  current = D_004704F8;
  if ((current == 2) && (D_00470560 != 0))
  {
    D_00470560(arg0, arg1, current);
    return;
  }
  D_00470560 = 0;
}

