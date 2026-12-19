#include "m2c_prelude.h"

s32 mc_sync(s32, volatile s32 *, volatile s32 *);
extern volatile s32 D_004704F8;
extern s32 D_004704FC;
extern void (* volatile D_0047055C)(s32, s32);

void FUN_001a1f90(void)
{
  volatile s32 command;
  volatile s32 result;
  if (D_004704F8 == 1)
  {
    if (mc_sync(1, &command, &result) == 1)
    {
      if (D_0047055C != 0)
      {
        D_0047055C(command, result);
      }
      else
      {
        D_004704F8 = 2;
        D_004704FC = result;
      }
    }
  }
}

