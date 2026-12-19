#include "m2c_prelude.h"

void FUN_002e7400(void *a, f32 b);
s32 query_sofdec_playback_state(s32);
extern f32 D_004703BC;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern void FUN_002e80f0();

typedef struct { s32 x0; f32 f4; s32 i8; s32 iC; } Sub;

void FUN_002e8190(u8 *arg0)
{
  void *p;
  Sub *s = (Sub *)(arg0 + 0x30);
  FUN_002e7400(s, 1.0f);
  s->f4 = s->f4 - D_004703BC;
  if ((D_00492FCE[0] | D_00493086[0]) & 8)
  {
    *(f32 *)&s->f4 = 50.0f;
    s->i8 = 1;
    *(void **)(arg0 + 0x1C) = FUN_002e80f0 == 0 ? 0 : (void *)FUN_002e80f0;
    return;
  }
  if (query_sofdec_playback_state(s->iC) == 3 || s->f4 <= 0.0f)
  {
    *(void **)(arg0 + 0x1C) = FUN_002e80f0 == 0 ? 0 : (void *)FUN_002e80f0;
  }
}
