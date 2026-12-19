#include "m2c_prelude.h"

void FUN_00288870(s32);
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_00470850;
extern s32 D_00470858;
extern void (*D_00470894)();
extern void FUN_0028c580();
extern void FUN_0028cce0();
extern void FUN_0028ddf0();

typedef struct { u8 pad[0x1C]; void (*f)(); } S;

void FUN_0028ce10(S *arg0)
{
  void (*p)();
  switch (D_004704F8)
  {
    case 2:
      break;

    case 3:
      D_004704FC = -5;
      break;

    default:
      return;

  }

  if (D_004704FC == 0)
  {
    FUN_00288870(0xD);
    p = FUN_0028ddf0;
    arg0->f = p == 0 ? 0 : p;
    D_00470850 = 0x3C;
    p = FUN_0028cce0;
    D_00470894 = p;
  }
  else
  {
    FUN_00288870(0xE);
    p = FUN_0028ddf0;
    arg0->f = p == 0 ? 0 : p;
    D_00470858 = 3;
    p = FUN_0028c580;
    D_00470894 = p;
  }
}

