#include "m2c_prelude.h"

typedef struct Sub { u8 pad[0x14]; f32 v; } Sub;
typedef struct Obj { u8 pad[0x5C]; f32 r; } Obj;
typedef struct Self {
  u8 pad0[0x1C];
  void *fn;
  u8 pad20[0x10];
  Sub sub;
  u8 pad48[0x0];
} Self;

extern void D_002808E0();
extern f32 D_004703BC;

static inline void SetFn(Self *a, void *p)
{
  if (p == 0)
    p = 0;
  a->fn = p;
}

void FUN_00280730(Sub *s);

void FUN_00280a00(Self *arg0)
{
  Obj *obj;
  Sub *s;
  f32 t;
  obj = *((Obj **) (((u8 *) arg0) + 0x38));
  t = (*((f32 *) (((u8 *) arg0) + 0x44))) + D_004703BC;
  *((f32 *) (((u8 *) arg0) + 0x44)) = t;
  s = &arg0->sub;
  if (!(t <= 14.0f))
  {
    s->v = 14.0f;
  }
  t = s->v;
  obj->r = t / 14.0f;
  FUN_00280730(s);
  if (s->v >= 14.0f)
  {
    void *fp;
    if (D_002808E0 == 0)
    {
      fp = 0;
    }
    else
    {
      fp = (void *) D_002808E0;
    }
    arg0->fn = fp;
  }
}


