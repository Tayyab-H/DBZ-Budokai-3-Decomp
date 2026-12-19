#include "m2c_prelude.h"

typedef struct { s16 key; s16 pad; } Key;
typedef struct { u8 pad[8]; volatile s32 count; Key keys[1]; } Motion;

s32 find_signed16_motion_key(Motion *m, f32 t)
{
  s32 i;
  s32 step;
  if (t < 1.0f)
  {
    return 0;
  }
  i = m->count >> 1;
  step = (m->count + 1) >> 1;
  while (step >= 2)
  {
    if ((f32) m->keys[i].key <= t)
      i += step >> 1;
    else
      i -= step >> 1;
    step = (step + 1) >> 1;
  }
  if ((f32) m->keys[i].key <= t)
    return i;
  return i - 1;
}
