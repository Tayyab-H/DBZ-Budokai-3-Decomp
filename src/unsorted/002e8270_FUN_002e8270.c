#include "m2c_prelude.h"

typedef struct { s32 a, b, c, d, e, f, g, h; s16 i; } Params;
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; } Slot;
s32 create_sofdec_playback_slot(Params *p);
void set_sofdec_playback_frame_parameters(s32, s32, s32);
extern s32 D_0046FD5C;
extern void FUN_002e8190();

void FUN_002e8270(void *arg0)
{
  Params p;
  Slot *new_var;
  Slot *s;
  void *f;
  p.b = 1;
  p.a = 0;
  new_var = (Slot *) (((u8 *) arg0) + 0x30);
  p.c = 0xA00000;
  s = new_var;
  p.i = 0;
  p.d = 0x280;
  p.e = 0x200;
  p.f = 3;
  p.g = -1;
  p.h = D_0046FD5C;
  s->xC = create_sofdec_playback_slot(&p);
  s->x4 = 0x43700000;
  s->x10 = 0;
  set_sofdec_playback_frame_parameters(s->xC, 0xF4E, 1);
  f = (void *) FUN_002e8190;
  if (f == 0)
  {
    f = 0;
  }
  *((void **) (((u8 *) arg0) + 0x1C)) = f;
}

