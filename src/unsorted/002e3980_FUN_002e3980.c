#include "m2c_prelude.h"

void FUN_001f07a0(void);
void FUN_0028df20(void);
void release_pool_block(s32);
extern s32 D_00470830;
extern void FUN_002e3a50();

typedef struct {
  u8 pad[0x18];
  s32 x18;
  u8 pad2[0x24 - 0x1C];
  s32 x24;
  s32 x28;
  s32 x2C;
} Sub;

typedef struct { u8 p[0x1C]; void (*x1C)(); u8 q[0x30-0x20]; Sub s; } Obj;
void FUN_002e3980(Obj *arg0)
{
  Sub *s;
  void (*fp)();
  s = &arg0->s;
  if (D_00470830 != 0)
  {
    switch (D_00470830)
    {
      case 1:
        s->x18 = 4;
        break;

      case 2:
        s->x18 = 5;
        break;

      default:
        s->x18 = 3;
        break;

    }

    if ((s->x28 != 0) && (s->x24 != 0))
    {
      release_pool_block(s->x28);
      s->x28 = 0;
      s->x24 = 0;
    }
    FUN_001f07a0();
    FUN_0028df20();
    s->x2C = 0;
    fp = FUN_002e3a50;
    arg0->x1C = fp == 0 ? 0 : fp;
  }
}

