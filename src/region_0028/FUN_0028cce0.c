#include "m2c_prelude.h"

void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(f32, s32, s32);
s32 FUN_001a2010(s32, s32, s32);
void FUN_00288870(s32);
extern s32 D_0047084C;
extern s32 D_00470850;
extern s32 D_00470854;
extern s32 D_00470858;
extern s32 D_00470864;
extern s32 D_00470868;
extern void (*D_00470894)();
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern f32 D_004E0614[];
extern void FUN_0028c580();
extern void FUN_0028d4d0();
extern void FUN_0028ddf0();

void FUN_0028cce0(u8 *arg0)
{
  void *p;
  if (--D_00470850 == 0 || ((*D_00492FCE | *D_00493086) & 0x4000))
  {
    if ((*D_00492FCE | *D_00493086) & 0x4000)
    {
      FUN_00143f20(*D_004E0614, 0, 0);
      if (!(*D_004E0614 <= 0.0f))
      {
        FUN_00143d60(0, 0, 3, 0);
      }
    }
    if (FUN_001a2010(D_0047084C, 0, 1))
    {
      FUN_00288870(4);
      p = (void *)FUN_0028ddf0;
      *(void **)(arg0 + 0x1C) = p == 0 ? 0 : p;
      D_00470858 = 3;
      D_00470894 = FUN_0028c580;
      D_00470854 = 1;
      return;
    }
    D_00470864 = 0;
    D_00470868 = 0;
    FUN_00288870(0x20);
    p = (void *)FUN_0028d4d0;
    *(void **)(arg0 + 0x1C) = p == 0 ? 0 : p;
  }
}
