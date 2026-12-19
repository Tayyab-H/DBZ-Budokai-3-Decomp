#include "m2c_prelude.h"

void FUN_00226030(s32, void *);
extern s8 *D_00470570;

typedef struct { s32 a; s32 b; s32 c; } Arg;

void FUN_001ad210(void)
{
  Arg arg;
  s8 *p = D_00470570;
  s8 *t;
  *(s32 *)(p + 0x88F8) = 7;
  *(s32 *)(p + 0x890C) = 0;
  *(s32 *)(p + 0x8910) = 0;
  switch (*(s16 *)(p + 0x7E2)) {
  case 0:
    t = *(s8 **)(p + 0x8938);
    arg.a = *(s32 *)(t + 0x1350);
    arg.b = *(s16 *)(t + 0x13A4);
    arg.c = 1;
    FUN_00226030(0, &arg);
    break;
  case 1:
  case 5:
    arg.a = -1;
    arg.b = -1;
    arg.c = 1;
    FUN_00226030(0, &arg);
    break;
  }
}
