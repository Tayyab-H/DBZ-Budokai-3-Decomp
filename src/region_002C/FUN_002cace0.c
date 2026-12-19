#include "m2c_prelude.h"

typedef struct { s64 a[3]; } S24 __attribute__((aligned(16)));
s32 FUN_002ca7d0(u8 *, S24 *);
extern S24 D_00456660;
typedef struct { u8 *p; u8 pad[0x1C]; s32 cnt; } G;
extern G *D_0047091C;

s32 FUN_002cace0(void)
{
  S24 sp20;
  G *g;
  s32 *cnt;
  u8 *v;
  u8 *a;
  sp20 = D_00456660;
  g = D_0047091C;
  cnt = &g->cnt;
  v = g->p;
  a = v + 0x1360;
  if (v[0xCB2] == 1 && FUN_002ca7d0(a, &sp20) != 0)
  {
    *cnt += 1;
  }
  return *cnt >= 1;
}
