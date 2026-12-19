#include "m2c_prelude.h"

typedef struct { s32 a; f32 b; s32 pad8; s16 c; s16 e; } S;
typedef struct { s32 a; f32 b; } T;
typedef struct { u8 pad[0x10]; void *p; } O;

extern float FUN_002cfdd0(void *track_set, float frame, float delta);
void process_masked_effect_track_set(s32, s32, f32);
void store_effect_template_block_index(s32);
extern f32 D_0051CD24[];

void FUN_001f5cb0(O *arg0)
{
  f32 f = D_0051CD24[0];
  S *s = (S *)arg0->p;
  if (f < 0.0f) return;
  if (s->a != 0) {
    store_effect_template_block_index(s->e);
    process_masked_effect_track_set(((T *)arg0->p)->a, 0, ((T *)arg0->p)->b);
    store_effect_template_block_index(0);
  }
  if (s->c != 0) {
    s->b = FUN_002cfdd0((void *)(u32)s->a, s->b, f);
  }
}
