#include "m2c_prelude.h"

typedef struct {
  s32 a;
  f32 time;
  s32 c;
  s32 d;
  s32 e;
  f32 rate;
  s32 on;
} TrackA;

typedef struct { s32 p0, p4, len, pC; } Key;
typedef struct { s32 p[5]; Key *keys; } Clip;
typedef struct { s32 n; Clip *clips[1]; } Set;

typedef struct {
  s32 a;
  f32 time;
  s32 pad8;
  s16 c;
  s16 e;
} TrackB;

extern float FUN_002cfdd0(void *track_set, float frame, float delta);
void process_masked_effect_track_set(s32 a, s32 b, f32 c);
void store_effect_template_block_index(s32 a);
void update_mapped_short_track_values(s32 a, s32 b, f32 c);
extern f32 D_0051CD24[];

void FUN_001f38f0(u8 *arg0)
{
  TrackA *t;
  TrackB *b;
  u8 *p;
  s32 k;
  f32 dt;

  t = *(TrackA **)(*(u8 **)(arg0 + 0x10) + 0xC);
  if (t != 0)
  {
    dt = *D_0051CD24;
    if (!(dt < 0.0f) && t->on != 0)
    {
      k = ((t->c + 1) << 16) | t->e;
      update_mapped_short_track_values(t->a, k, t->time);
      t->time = t->time + t->rate * dt;
      if (!(t->time < (f32)(*(Clip **)((((k >> 16) - 1) << 2) + t->a + 4))->keys[k & 0xFFFF].len))
      {
        t->time = 0.0f;
      }
    }
  }
  arg0 = *(u8 **)(arg0 + 0x10);
  p = arg0;
  b = *(TrackB **)(p + 0x10);
  if (b != 0)
  {
    dt = *D_0051CD24;
    if (!(dt < 0.0f))
    {
      if (b->a != 0)
      {
        TrackB *v;
        store_effect_template_block_index(b->e);
        v = *(TrackB **)(p + 0x10);
        process_masked_effect_track_set(v->a, 0, v->time);
        store_effect_template_block_index(0);
      }
      if (b->c != 0)
      {
        b->time = FUN_002cfdd0((void *)(u32)b->a, b->time, dt);
      }
    }
  }
}
