#include "m2c_prelude.h"

void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
void FUN_00288870(s32);
void FUN_0028dda0();
void FUN_0028ddb0();
extern s32 D_00470850;
extern s32 D_00470858;
extern u8 *D_0047088C;
extern void *D_00470894;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern f32 D_004E0614[];

void FUN_0028a9e0(void)
{
  void *v;
  if (((--D_00470850) == 0) || (((*D_00492FCE) | (*D_00493086)) & 0x4000))
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    D_00470858 = 1;
    FUN_00288870(-1);
    {
      u8 *p;
      void *w0;
      void *w;
      p = D_0047088C;
      w = (void *) FUN_0028ddb0;
      *((void **) (p + 0x1C)) = w == 0 ? 0 : w;
    }
    D_00470894 = (void *) FUN_0028dda0;
  }
}

