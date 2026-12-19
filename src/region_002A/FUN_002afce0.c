#include "m2c_prelude.h"

typedef struct { u8 pad[0x50]; s32 x50; } Q;
typedef struct { u8 pad[4]; s16 x4; u8 pad2[0x40 - 6]; Q *x40; } S0;
typedef struct { s32 *x0; u8 pad[0xC]; s32 x10; u8 pad2[4]; void *x18; S0 *x1C; } A;

void FUN_002a9ae0(s32, s32, Q *, s32);
void release_file_request(void *, s32);
void set_character_resource_file_mode(s32);

s32 FUN_002afce0(A *arg0, s32 *arg1)
{
  s32 *p0;
  S0 *s0;
  p0 = arg0->x0;
  s0 = arg0->x1C;
  if (s0->x4 != 3)
    return 3;
  arg0->x10 = 0;
  {
  s32 v = *p0;
  FUN_002a9ae0(v, *arg1, s0->x40, s0->x40->x50);
  }
  s0->x40 = 0;
  release_file_request(s0, 0);
  if (arg0->x18 != 0)
    release_file_request(arg0->x18, 0);
  arg0->x18 = 0;
  arg0->x1C = 0;
  set_character_resource_file_mode(0);
  return 1;
}
