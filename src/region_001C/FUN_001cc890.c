#include "m2c_prelude.h"

typedef struct {
  s32 a0;
  f32 a4;
  void (*a8)(void *);
} Sub;

void *register_tcb(void *fn, s32 a, s32 b, s32 c, s32 d, void *e);
void retire_tcb_record(void *);
extern void FUN_001cb010();
extern void FUN_001cb020();
extern s32 D_004692B0[];
extern s8 *D_00470570;

s32 FUN_001cc890(void **arg0, void *arg1)
{
  s32 *p = *(s32 **)((s8 *)arg1 + 0x2C);
  s8 *o = (s8 *)*arg0;
  s32 s2 = p[0];
  s32 s1 = p[1];
  s32 s0 = p[2];
  s8 *t;
  Sub *sub;
  s8 *g;

  t = register_tcb(FUN_001cb020, 0, *(s32 *)(o + 0x10), *(s32 *)(o + 0x14), *(s32 *)(o + 0x18), D_004692B0);
  *(s32 *)(t + 0x30) = 0;
  *(f32 *)(t + 0x34) = (f32)s2;
  *(void **)(t + 0x38) = FUN_001cb010;
  *(s32 *)(t + 0x3C) = ((s32 *)(D_00470570 + 0x8934))[s0];
  *(s32 *)(t + 0x40) = s1;
  g = D_00470570;
  sub = (Sub *)(t + 0x30);
  if (*(s32 *)(g + 0x88EC) == 0) {
    sub->a0++;
    if (!((f32)sub->a0 * *(f32 *)(g + 0x88F0) < sub->a4)) {
      sub->a8(t);
      retire_tcb_record(t);
    }
  }
  return 1;
}
