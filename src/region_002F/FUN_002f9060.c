#include "wheel_position.h"

typedef WheelPosition Ent;

typedef struct Obj {
  s8 pad0[9];
  s8 arg;
  s8 flag;
  s8 padB;
  s8 count;
  s8 padD[0x13];
  f32 timer;
  s8 pad24[0x14];
  Ent ents[1];
} Obj;

void FUN_002f8a40(Obj *o);
void FUN_002f91b0();
extern f32 D_004703BC;

void FUN_002f9060(u8 *arg0)
{
  Obj *o = *(Obj **)(arg0 + 0x30);
  s32 i;
  Ent *e;
  u8 *p;
  void (*cb)();

  i = 0;
  if (i < o->count)
  {
    p = (u8 *)o;
    do
    {
      e = (Ent *)(p + 0x38);
      if (*(s16 *)(p + 0x38) != 0 && e->enabled != 0)
      {
        e->val += e->step;
        FUN_002f8860(e, o->arg);
      }
      i++;
      p += 0x1C;
    } while (i < o->count);
  }
  FUN_002f8a40(o);
  if ((o->timer -= D_004703BC) <= 0.0f)
  {
    i = 0;
    if (i < o->count)
    {
      p = (u8 *)o;
      do
      {
        e = (Ent *)(p + 0x38);
        if (*(s16 *)(p + 0x38) != 0)
        {
          e->val = *(s32 *)((u8 *)o + e->idx * 8 + 0x480);
          e->step = 0;
          FUN_002f8860(e, o->arg);
        }
        i++;
        p += 0x1C;
      } while (i < o->count);
    }
    o->flag = 1;
    *(void **)(arg0 + 0x1C) = (cb = FUN_002f91b0) == 0 ? 0 : cb;
  }
}
