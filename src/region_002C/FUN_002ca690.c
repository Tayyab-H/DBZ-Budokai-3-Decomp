#include "m2c_prelude.h"

typedef struct { s32 *p; s8 pad[0x1C]; s32 state; } G;
extern G *D_0047091C;

typedef struct { s16 a; s16 b; } E;
typedef struct { s8 pad0[2]; s16 count; s8 pad4[2]; s8 id; u8 flag; s8 pad8[4]; E **list; } O;

s32 FUN_002ca690(O *o)
{
  G *g = D_0047091C;
  s32 i;
  s32 r = -2;
  if (g->state != 2)
    return r;
  if (*(s32 *)((s8 *)g->p + 0x1350) == o->id && o->flag <= 0) {
    for (i = 0; i < o->count; i++) {
      E *e = o->list[i];
      if (e->a == 0 && e->b == 3) {
        r = i;
        g->state++;
        break;
      }
    }
  }
  return r;
}
