#include "m2c_prelude.h"

void FUN_00281870(void *);
extern void FUN_00281c60();

typedef struct { s8 pad0[2]; s8 b2; s8 pad3[5]; s8 b8; s8 pad9[3]; s32 c; } S;

void FUN_00282830(void *arg0)
{
  S *s = *(S **)((s8 *)arg0 + 0x30);
  s8 t = s->b2;
  switch (t) { case 1: case 2: case 3: break; default: return; }
  FUN_00281870(s);
  s->c = 0x41F00000;
  s->b2 = 4;
  s->b8 = 4;
  *(void **)((s8 *)arg0 + 0x1C) = (FUN_00281c60 == 0) ? 0 : (void *)FUN_00281c60;
}
