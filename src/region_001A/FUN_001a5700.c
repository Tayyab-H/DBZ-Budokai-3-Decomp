#include "m2c_prelude.h"

typedef struct { u8 pad[0xC]; s32 off; } Ent;
typedef struct { u8 pad[0x14]; s32 count; Ent *ents; } Obj;

void FUN_001a5700(Obj *o)
{
  s32 i;
  if (o->count > 0 && o->ents != 0)
  {
    o->ents = (Ent *)((u8 *)o + (s32)o->ents);
    for (i = 0; i < o->count; i++)
    {
      o->ents[i].off = (s32)((u8 *)o + o->ents[i].off);
    }
  }
}
