#include "m2c_prelude.h"

typedef struct { s32 v; s32 a; } Key;
typedef struct { s32 pad0; s32 pad4; volatile s32 n; Key k[1]; } Motion;

s32 find_signed32_motion_key(Motion *m, f32 t)
{
  s32 i;
  s32 step;
  if (t < 1.0f)
    return 0;
  i = m->n >> 1;
  step = (m->n + 1) >> 1;
  while (step >= 2)
  {
    if ((f32) m->k[i].v <= t)
      i += step >> 1;
    else
      i -= step >> 1;
    step = (step + 1) >> 1;
  }
  if ((f32) m->k[i].v <= t)
    return i;
  return i - 1;
}
