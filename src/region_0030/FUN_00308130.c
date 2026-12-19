#include "m2c_prelude.h"

s8 FUN_0027dab0(s32);
void FUN_0027e120(s32);
s32 FUN_002f0570(u8);
void FUN_003077e0(void *);
extern s16 D_005C412E[];
extern s16 D_005C4130[];
extern s16 D_005C4132[];
extern s16 D_005C4134[];
extern s16 D_005C4136[];
extern void FUN_00307f10();

typedef struct { u8 pad[8]; s32 a8; s32 pc; s32 a10; u8 pad2[9]; u8 b1d; } S;

void FUN_00308130(void *arg0)
{
  S *s = *(S **)((u8 *)arg0 + 0x30);
  void *fp;
  FUN_003077e0(s);
  if (FUN_0027dab0(s->a8) >= 7) {
    FUN_0027e120(s->a8);
    s->a8 = 0;
    D_005C4132[0] = 0;
    D_005C412E[0] = 0;
    D_005C4134[0] = 0;
    D_005C4130[0] = 0;
    D_005C4136[0] = s->b1d;
    s->a10 = FUN_002f0570(s->b1d);
    fp = FUN_00307f10;
    if (fp == 0) fp = 0;
    *(void **)((u8 *)arg0 + 0x1C) = fp;
  }
}
