#include "m2c_prelude.h"

extern volatile s32 D_004704F8;
extern volatile s32 D_004704FC;
extern void (*volatile D_00470560)(s32, s32, s32);

void FUN_001a2dc0(s32 command, s32 result)
{
  s32 state;
  if (result == 0)
    D_004704F8 = 2;
  else
    D_004704F8 = 3;
  D_004704FC = result;
  state = D_004704F8;
  if (state == 2 && D_00470560 != 0)
    D_00470560(command, result, state);
  else
    D_00470560 = 0;
}
