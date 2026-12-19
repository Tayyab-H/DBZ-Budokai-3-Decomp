#include "m2c_prelude.h"

s32 FUN_002ffd20(s32);
typedef struct { s32 a; s32 b; } Pair;
typedef struct { Pair p[4]; } Tbl;
extern Tbl D_00458C20;
extern u8 *D_00470974;

typedef struct { s32 v; s32 pad; s32 c; u8 rest[0x24]; } Ent;

void FUN_002fc9f0(void)
{
  Tbl t;
  Ent *e;
  s32 i;
  Pair *p;
  t = D_00458C20;
  p = t.p;
  e = (Ent *)(D_00470974 + 0x19C);
  for (i = 0; i < 4; i++, p++, e++) {
    if (e->v == p->a) {
      if (FUN_002ffd20(i) != 0) {
        e->v = p->b;
        if (e->c < 0xB) e->c = 0xA - e->c; else e->c = 0;
      }
    } else {
      if (FUN_002ffd20(i) == 0) {
        e->v = p->a;
        if (e->c < 0xB) e->c = 0xA - e->c; else e->c = 0;
      }
    }
  }
}
