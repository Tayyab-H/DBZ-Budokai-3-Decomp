#include "m2c_prelude.h"

typedef struct { s32 time; s32 pad[3]; } Key;
typedef struct { s32 pad[2]; volatile s32 n; Key k[1]; } Hdr;

s32 find_transform_channel_key(Hdr *h, f32 t)
{
  s32 i;
  s32 step;
  if (t < 1.0f)
    return 0;
  i = h->n >> 1;
  step = (h->n + 1) >> 1;
  while (step >= 2)
  {
    if ((f32) h->k[i].time <= t)
      i += step >> 1;
    else
      i -= step >> 1;
    step = (step + 1) >> 1;
  }
  if ((f32) h->k[i].time <= t)
    return i;
  return i - 1;
}
