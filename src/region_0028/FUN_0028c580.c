#include "m2c_prelude.h"
void FUN_00143f20(float, s32, s32);
M2C_UNK FUN_00143d60();
M2C_UNK FUN_00288870();
extern void FUN_0028dda0(), FUN_0028ddb0(), FUN_0028ddf0(), FUN_0028a730(), FUN_0028b720();
extern s32 D_00470048, D_00470854, D_0047085C, D_00470864, D_00470868;
extern void (*D_00470894)();
extern u16 D_00492FCE[], D_00493086[];
extern f32 D_004E0614[];
void FUN_0028c580(u8 *arg0)
{
  void *p;
  if ((*D_00492FCE | *D_00493086) & 0x4000)
  {
    FUN_00143f20(*D_004E0614, 0, 0);
    if (!(*D_004E0614 <= 0.0f))
      FUN_00143d60(0, 0, 3, 0);
    switch (D_00470048)
    {
    case 0:
      FUN_00288870(2);
      p = (void *)FUN_0028ddf0;
      *(void **)(arg0 + 0x1C) = p == 0 ? 0 : p;
      D_00470894 = FUN_0028a730;
      D_00470854 = 1;
      return;
    case 2:
      FUN_00288870(-1);
      p = (void *)FUN_0028ddb0;
      *(void **)(arg0 + 0x1C) = p == 0 ? 0 : p;
      D_00470894 = FUN_0028dda0;
      return;
    case 4:
    case 5:
    case 9:
    case 10:
    case 8:
      FUN_00288870(D_0047085C);
      p = (void *)FUN_0028ddf0;
      *(void **)(arg0 + 0x1C) = p == 0 ? 0 : p;
      D_00470854 = 0;
      D_00470864 = 0;
      D_00470894 = FUN_0028b720;
      D_00470868 = 0;
      return;
    default:
      FUN_00288870(-1);
      p = (void *)FUN_0028ddb0;
      *(void **)(arg0 + 0x1C) = p == 0 ? 0 : p;
      D_00470894 = FUN_0028dda0;
      break;
    }
  }
}
