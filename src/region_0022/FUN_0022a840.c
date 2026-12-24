#include "m2c_prelude.h"

typedef struct N { s32 a; void *p; s32 pad[4]; struct N *next; s32 dur; } N;

void sample_render_track_a(void *p, void *output, s32 index, f32 t);

void FUN_0022a840(N *n, void *output, s32 index, f32 t)
{
  N *nx = n->next;
  while (nx != 0) {
    f32 f = (f32)n->dur;
    if (!(f <= t)) break;
    n = nx;
    nx = nx->next;
    t -= f;
  }
  sample_render_track_a(n->p, output, index, t);
}
