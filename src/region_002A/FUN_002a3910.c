#include "m2c_prelude.h"

M2C_UNK FUN_002a2020();
M2C_UNK release_file_request();

typedef struct { s32 pad0[4]; s32 f10; s32 pad14; void *f18; void *f1C; } A;
typedef struct { s32 pad0; s16 f4; s16 pad6; s32 pad8[14]; void *f40; } S;

s32 FUN_002a3910(A *arg0, void *arg1)
{
  s32 *p0 = *(s32 **)arg0;
  S *s = arg0->f1C;
  s32 v = *(s32 *)((s8 *)(*(void **)((s8 *)arg1 + 0x2C)) + 4);
  void *a2;
  void *t;
  if (s->f4 != 3)
    return 3;
  a2 = s->f40;
  FUN_002a2020(*p0, (v + 1) & 1, a2, *(s32 *)((s8 *)a2 + 0x50));
  s->f40 = 0;
  release_file_request(s, 0);
  t = arg0->f18;
  if (t != 0)
    release_file_request(t, 0);
  arg0->f18 = 0;
  arg0->f1C = 0;
  arg0->f10 = 0;
  return 1;
}
