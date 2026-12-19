#include "m2c_prelude.h"

typedef struct { s32 a[3]; s32 off; } Ent;
typedef struct { s32 pad[4]; s32 count; Ent *ents; u8 *other; } Obj;

void FUN_00219e00(Obj *o)
{
  Ent *p;
  s32 i;
  if (o->other != 0)
  {
    o->other = ((u8 *) o) + ((s32) o->other);
  }
  if (o->ents != 0)
  {
    o->ents = (Ent *) (((u8 *) o) + ((s32) o->ents));
    p = o->ents;
    for (i = 0; i < o->count; i++)
    {
      p->off = ((s32) o) + ((int) p->off);
      p++;
    }

  }
}

