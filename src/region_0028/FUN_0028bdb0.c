#include "m2c_prelude.h"

s32 FUN_001a22f0(s32, s32, s32);
void FUN_00288870(s32);
extern void FUN_0028ddf0();
extern s32 D_00453740[];
extern s32 D_004704F8;
extern s32 D_0047084C;
extern s32 D_00470858;
extern void (*D_00470894)();
extern s32 D_00470898;
extern void FUN_0028c580();

void FUN_0028bdb0(u8 *arg0)
{
  void (*p)();
  do {
    if (!(D_00470898 & 1)) {
      if (FUN_001a22f0(D_0047084C, 0, D_00453740[D_00470898 >> 1]) != 0) {
        D_00470898 += 2;
      } else {
        D_00470898 += 1;
        return;
      }
    } else {
      switch (D_004704F8) {
      case 2:
      case 3:
        D_00470898 += 1;
        break;
      default:
        return;
      }
    }
  } while (D_00470898 < 2);
  FUN_00288870(0x13);
  *(void (**)())(arg0 + 0x1C) = FUN_0028ddf0 == 0 ? 0 : FUN_0028ddf0;
  D_00470858 = 3;
  D_00470894 = FUN_0028c580;
}
