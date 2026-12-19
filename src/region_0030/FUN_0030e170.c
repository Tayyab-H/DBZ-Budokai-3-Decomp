#include "m2c_prelude.h"

typedef struct { s32 slot; s32 pad4; f32 t; } Sub;
typedef struct { u8 pad[0x1C]; s32 x1c; u8 pad2[0x10]; Sub s; } Obj;

void FUN_0030dc70(Sub *);
void destroy_sofdec_playback_slot(s32);
s32 query_sofdec_playback_state(s32);
void stop_sofdec_playback_slot(s32);
extern f32 D_004703BC;

void FUN_0030e170(Obj *arg0)
{
  Sub *s = &arg0->s;
  FUN_0030dc70(s);
  s->t += D_004703BC;
  switch (query_sofdec_playback_state(s->slot)) {
  case 1:
  case 2:
    return;
  }
  if (s->slot >= 0) {
    stop_sofdec_playback_slot(s->slot);
    destroy_sofdec_playback_slot(s->slot);
    s->slot = -1;
  }
  arg0->x1c = 0;
}
