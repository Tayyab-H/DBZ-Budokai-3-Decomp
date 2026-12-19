#include "m2c_prelude.h"

typedef struct { s32 pad; s32 count; } Obj;

void FUN_001f5b10(Obj *o, unsigned int arg1)
{
  s32 i;
  s8 *p;
  if (0 < o->count)
  {
    i = 0;
    p = (s8 *)o;
    do
    {
      *(s32 *)(p + 8) = (s32)arg1;
      i++;
      p += 8;
    }
    while (i < o->count);
  }
}
