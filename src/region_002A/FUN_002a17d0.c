#include "m2c_prelude.h"

void FUN_00284040(s32);
void FUN_00284060(s32, s32);
void FUN_00284130(void);
void FUN_00284380(void);
s32 FUN_002a1020(s32);
void FUN_002a1510(s32);
f32 FUN_002b06a0(void);
extern u8 *D_004708D0;
extern u8 D_004E6560[];
extern s32 D_00511448[];
extern void FUN_002a1700();

void FUN_002a17d0(u8 *arg0)
{
  unsigned int new_var;
  u8 *p = D_004708D0;
  s32 a1;
  *((f32 *) (p + 0x5C)) += FUN_002b06a0();
  FUN_002a1510(0);
  FUN_00284380();
  FUN_00284130();
  if (FUN_002a1020(3) == 0)
  {
    *((f32 *) (p + 0x5C)) = 10.0f;
    *((f32 *) (p + 0x60)) = 10.0f;
    {
      *((void **) (arg0 + 0x1C)) = (FUN_002a1700 == 0) ? (0) : ((void *) FUN_002a1700);
    }
    {
      u8 *b = D_004E6560;
      a1 = (new_var = *((s32 *) (p + 0xF4))) + D_00511448[0];
      if (a1 > 0xF1B30)
      {
        a1 = 0xF1B30;
      }
      FUN_00284060(*((s32 *) (b + 0x2AEE8)), a1);
    }
    FUN_00284040(0xA);
  }
}

