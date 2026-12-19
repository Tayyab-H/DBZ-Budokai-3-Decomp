#include "m2c_prelude.h"

void FUN_002a9930(s32, s32, void *, s32);
void release_file_request(void *, s32);

typedef struct { s32 pad0; s16 state; s16 pad6; s32 pad8[14]; void *req; } S0;
typedef struct { s32 *p0; s32 pad[3]; s32 f10; s32 pad14; void *f18; S0 *f1C; } A0;

s32 FUN_002afb20(A0 *arg0, void *arg1)
{
  S0 *s0 = arg0->f1C;
  s32 *p = arg0->p0;
  s32 a1 = *(s32 *)((s8 *)*(void **)((s8 *)arg1 + 0x2C) + 4);
  void *a2;
  if (s0->state != 3)
    return 3;
  arg0->f10 = 0;
  a2 = s0->req;
  FUN_002a9930(*p, a1, a2, *(s32 *)((s8 *)a2 + 0x50));
  s0->req = 0;
  release_file_request(s0, 0);
  if (arg0->f18 != 0)
    release_file_request(arg0->f18, 0);
  arg0->f18 = 0;
  arg0->f1C = 0;
  return 1;
}
