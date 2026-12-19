#include "m2c_prelude.h"
#include "render_effect_sampler.h"

typedef struct N { s32 a; s32 pad[2]; void *p; s32 pad2[2]; struct N *next; s32 dur; } N;


void sample_render_effect_scale_from_segment_chain(f32 t, void *segment, void *output, s32 previous_key)
{
  N *n = segment;
  N *nx = n->next;
  while (nx != 0) {
    f32 f = (f32)n->dur;
    if (!(f <= t)) break;
    n = nx;
    nx = nx->next;
    t -= f;
  }
  sample_render_effect_scale(t, n->p, output, previous_key);
}
