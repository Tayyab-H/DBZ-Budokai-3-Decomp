#include "m2c_prelude.h"

void FUN_001b0d60(void);
s32 FUN_00225380(void);
extern void (*D_00468300[])(void);
extern u8 *D_00470570;
extern s32 D_00470574;

#define F(o) (*(f32 *)(D_00470570 + (o)))

void FUN_001ad0e0(void)
{
  F(0x8910) = F(0x890C);
  F(0x890C) = F(0x890C) + F(0x88F0);
  if (!(F(0x890C) <= 1e8f))
  {
    *(s32 *)(D_00470570 + 0x8910) = 0;
    F(0x890C) = F(0x88F0);
  }
  switch (FUN_00225380())
  {
    case 4:
    case 0:
    case 1:
      FUN_001b0d60();
      break;
    case 3:
      D_00468300[0]();
      break;
    case 2:
      D_00470574 = 4;
      D_00468300[0]();
      break;
  }
}
