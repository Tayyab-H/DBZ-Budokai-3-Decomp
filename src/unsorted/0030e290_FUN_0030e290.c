#include "m2c_prelude.h"
typedef struct tcb_record tcb_record;


typedef struct {
  s32 a, b, c, d, e, f, g, h;
  s16 i;
} Params;

s32 create_sofdec_playback_slot(Params *p);
extern s32 D_0046FD5C;
extern void FUN_0030e220();

typedef struct {
  s32 x0;
  s32 x4;
  s32 x8;
  s32 xC;
} Sub;

void FUN_0030e290(tcb_record *record)
{
  u8 *arg0 = (u8 *)record;
  Params p;
  Sub *s;
  void *v;
  p.b = 1;
  p.a = 0;
  s = (Sub *) (arg0 + 0x30);
  p.c = 0x600000;
  p.i = 0;
  p.d = 0x400;
  p.e = 0x200;
  p.f = 3;
  p.g = -1;
  p.h = D_0046FD5C;
  s->x0 = create_sofdec_playback_slot(&p);
  s->x8 = 0;
  s->xC = 0;
  v = (void *) FUN_0030e220;
  if (v == 0)
  {
    v = 0;
  }
  *((void **) (arg0 + 0x1C)) = v;
}
