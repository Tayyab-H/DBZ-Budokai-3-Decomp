#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_0023a240 (.L0023A398). */

s32 FUN_0021c3d0(s32);
u8 * FUN_0021c400();
M2C_UNK FUN_0023a000();
extern u8 *D_00470570;
extern f32 D_00470710;
extern void FUN_00239cc0();
extern void FUN_0023a150();

typedef struct Sub30 {
  f32 timer;
  s32 pad4;
  s32 count;
  s32 padC[5];
  u8 *owner;
  s32 flag;
} Sub30;

typedef struct Obj {
  u8 pad0[0x1C];
  void *func;
  u8 pad20[0x10];
  Sub30 sub;
} Obj;

void FUN_0023a240(Obj *arg0)
{
  Sub30 *s;
  s32 *info;
  void *f;
  u8 *o;

  if (*(s32 *) (D_00470570 + 0x88EC) == 0)
  {
    s = &arg0->sub;
    info = (s32 *) FUN_0021c400(FUN_0021c3d0(s->pad4));
    if (info[0] & 4)
    {
      if (s->flag != 0)
      {
        s->flag = 0;
        s->timer = 0.0f;
        if (info[3] >= 9999) s->count = 9999; else s->count = info[3];
      }
      else if (info[3] != s->count)
      {
        s->timer = 0.0f;
        if (info[3] >= 9999) s->count = 9999; else s->count = info[3];
      }
      else
      {
        s->timer += D_00470710;
      }
    }
    else
    {
      s->flag = 1;
      s->timer += D_00470710;
    }
    FUN_0023a000(s, 1);
    if (!(info[0] & 4) && !(s->timer < 60.0f))
    {
      f = (void *) FUN_0023a150;
      if (f == 0) f = 0;
      arg0->func = f;
      f = (void *) FUN_00239cc0;
      o = s->owner;
      if (f == 0) f = 0;
      *(void **) (o + 0x1C) = f;
      s->timer = 0.0f;
    }
  }
}

#if 0
void FUN_0023a240_old(u8 *arg0);

#endif










