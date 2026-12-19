#include "m2c_prelude.h"

void FUN_003077e0(void *);
void FUN_00307af0(void *);
void sample_render_track_c_from_segment_chain(s32, f32 *, s32, f32);
void FUN_003081f0();
extern f32 D_004703BC;

typedef struct { void **p0; u8 pad[0x30]; f32 f34; f32 f38; s32 i3c; f32 f40; } S;

static inline int dec(S *s, f32 lim)
{
  s->f40 = s->f40 - D_004703BC;
  return s->f40 <= lim;
}

void FUN_00308450(u8 *arg0)
{
  f32 v[8];
  void *fp;
  S *s = *(S **)(arg0 + 0x30);
  f32 t;
  FUN_003077e0(s);
  s->f40 = s->f40 - D_004703BC;
  if (s->f40 <= 0.0f)
  {
    sample_render_track_c_from_segment_chain(*(s32 *)((u8 *)((void **)s->p0)[7] + 0x24), v, -1, 0.0f);
    s->f34 = v[0];
    s->f38 = v[1];
    s->i3c = 0x42700000;
    FUN_00307af0(s);
    fp = (void *)FUN_003081f0;
    if (fp == 0) fp = 0;
    *(void **)(arg0 + 0x1C) = fp;
  }
}
