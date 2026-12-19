#include "m2c_prelude.h"

s32 FUN_0011a220();
M2C_UNK release_pool_block();
extern s32 D_004704F0;
extern s32 D_004704F4;
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_00470548;
extern s32 D_0047054C;
extern s32 D_00470554;
extern M2C_UNK *D_0047055C;
extern s32 D_00470560;
extern void FUN_001a2dc0();

void FUN_001a31b0(s32 command, s32 result)
{
  if (FUN_0011a220(D_00470554) == 0)
  {
    D_004704F0 = 5;
    D_004704F4 = 3;
    D_004704F8 = 1;
    D_004704FC = 0;
    D_0047055C = &FUN_001a2dc0;
  }
  else
  {
    D_004704F8 = 3;
    if (((D_0047054C & ((char) (((((((((0xFFFFFFFFFFFFFFFFu & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu) & 0xFFFFu))) != 0) && (D_00470548 != 0))
    {
      release_pool_block(D_0047054C);
    }
    D_0047054C = 0;
  }
  D_00470560 = 0;
}
