#include "m2c_prelude.h"

void FUN_002a9ea0(s32, s32, void *, s32);
void release_file_request(void *, s32);

typedef struct { s32 pad[0x10]; void *p40; } S0;
typedef struct { s32 *p0; s32 pad[3]; s32 p10; s32 pad2; void *p18; S0 *p1C; } A0;

s32 FUN_002b04f0(A0 *arg0, s32 *arg1)
{
  s32 *a2;
  S0 *s0;
  a2 = arg0->p0;
  s0 = arg0->p1C;
  if (*(s16 *)((u8 *)s0 + 4) != 3)
    return 3;
  arg0->p10 = 0;
  {
    void *p = s0->p40;
    FUN_002a9ea0(*a2, *arg1, p, *(s32 *)((u8 *)p + 0x50));
  }
  s0->p40 = 0;
  release_file_request(s0, 0);
  if (arg0->p18 != 0)
    release_file_request(arg0->p18, 0);
  arg0->p18 = 0;
  arg0->p1C = 0;
  return 1;
}
