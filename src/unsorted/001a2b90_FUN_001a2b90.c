#include "m2c_prelude.h"

extern volatile s32 D_004704F8;
extern volatile s32 D_004704FC;
extern volatile s32 D_00470554;
extern void (* volatile D_00470560)(s32, s32);

void FUN_001a2b90(s32 arg0, s32 arg1)
{
  if (arg1 >= 0)
  {
    D_004704F8 = 2;
    D_00470554 = arg1;
  }
  else
  {
    D_004704F8 = 3;
  }
  D_004704FC = arg1;
  if ((D_004704F8 == 2) && (D_00470560 != 0))
  {
    D_00470560(arg0, arg1);
  }
  else
  {
    D_00470560 = 0;
  }
}


