#include "m2c_prelude.h"

typedef struct {
  s32 count;
  f32 limit;
  void (*cb)(void *);
} Sub;

u8 *register_tcb(void *, s32, s32, s32, s32, void *);
void retire_tcb_record(void *);
extern void FUN_001cafe0();
extern void FUN_001cb020();
extern u8 D_004692B0[];
extern u8 *D_00470570;

s32 FUN_001cc610(u8 **arg0, u8 *arg1)
{
  s32 *p = *(s32 **)(arg1 + 0x2C);
  u8 *q = *arg0;
  s32 c, b, a;
  u8 *t;
  Sub *s;
  u8 *g;
  a = p[0];
  b = p[1];
  c = p[2];
  t = register_tcb(FUN_001cb020, 0, *(s32 *)(q + 0x10), *(s32 *)(q + 0x14), *(s32 *)(q + 0x18), D_004692B0);
  *(s32 *)(t + 0x30) = 0;
  *(f32 *)(t + 0x34) = (f32)a;
  *(void **)(t + 0x38) = FUN_001cafe0;
  *(s32 *)(t + 0x3C) = c;
  *(s32 *)(t + 0x40) = b;
  g = D_00470570;
  s = (Sub *)(t + 0x30);
  if (*(s32 *)(g + 0x88EC) == 0)
  {
    s->count++;
    if (!((f32)s->count * *(f32 *)(g + 0x88F0) < s->limit))
    {
      s->cb(t);
      retire_tcb_record(t);
    }
  }
  return 1;
}
