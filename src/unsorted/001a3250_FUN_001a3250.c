#include "m2c_prelude.h"

s32 FUN_0011a588();
extern s32 D_004704F0;
extern s32 D_004704F4;
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_0047054C;
extern s32 D_00470554;
extern s32 D_00470558;
extern void (*D_0047055C)();
extern void (*D_00470560)();
extern void FUN_001a2d40();
extern void FUN_001a32d0();

void FUN_001a3250(void)
{
  if (FUN_0011a588(D_00470554, D_0047054C, D_00470558) == 0)
  {
    D_004704F0 = 6;
    D_004704F4 = 6;
    D_004704F8 = 1;
    D_004704FC = 0;
    D_0047055C = FUN_001a2d40;
    D_00470560 = FUN_001a32d0;
  }
  else
  {
    D_004704F8 = 3;
    D_00470560 = 0;
  }
}
