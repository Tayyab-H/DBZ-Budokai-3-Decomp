#include "m2c_prelude.h"

s32 FUN_0011a220();
extern s32 D_004704F0;
extern s32 D_004704F4;
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_00470554;
extern M2C_UNK *D_0047055C;
extern s32 D_00470560;
extern void FUN_001a2dc0();

void FUN_001a32d0(void)
{
  if (FUN_0011a220(D_00470554) == 0)
  {
    D_004704F0 = 6;
    D_004704F4 = 3;
    D_004704F8 = 1;
    D_004704FC = 0;
    D_0047055C = &FUN_001a2dc0;
  }
  else
  {
    D_004704F8 = 3;
  }
  D_00470560 = 0;
}


