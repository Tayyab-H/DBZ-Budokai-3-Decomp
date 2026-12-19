#include "m2c_prelude.h"

void transfer_character_model_motion_matrices(void *a, void *b, s32 c);

typedef struct { s32 a; s32 b; s32 c; s32 d; } Ent;
typedef struct { u8 pad[0x14]; s32 count; Ent *ents; } Track;
typedef struct { u8 pad[0x2C]; Track *tracks[16]; } Model;

typedef struct {
  u8 pad0[0x530];
  void *m530;
  u8 pad1[0x540 - 0x534];
  Model *m540;
  u8 pad2[0x640 - 0x544];
  s32 sel;
  s32 f644;
  s32 f648;
  u8 pad3[0x66C - 0x64C];
  s8 lock;
} Obj;

static inline s32 check(Model *m, s32 v)
{
  s32 idx = v & 0xFFFF;
  s32 t = (v >> 16) - 1;
  Track *tr;
  if (t < 0) return 0;
  if (t >= 16) return 0;
  tr = m->tracks[t];
  if (tr == 0) return 0;
  if (idx >= 0 && idx < tr->count && tr->ents[idx].b > 0) return 1;
  return 0;
}

void select_character_animation_track(Obj *o, s32 arg1, s32 arg2)
{
  Model *m = o->m540;
  void *a3 = o->m530;
  if (o->lock != 0) return;
  o->sel = arg1 | 0x10000;
  o->f644 = 0;
  o->f648 = arg2;
  if (!check(m, o->sel)) {
    if (o->lock == 0) {
      o->sel = -1;
      o->f644 = 0;
      o->f648 = 0;
    }
    return;
  }
  transfer_character_model_motion_matrices(m, a3, 1);
}
