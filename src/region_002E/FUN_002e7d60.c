#include "m2c_prelude.h"

typedef struct { f32 a; f32 b; } Sub;
typedef struct { u8 pad[0x1C]; void (*fn)(); u8 pad2[0x10]; Sub s; } Obj;

void FUN_002e70e0(Sub *arg0, f32 arg1);
extern f32 D_004703BC;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern void FUN_002e7c20();
extern void FUN_002e7cb0();

static inline void setfn(Obj *o, void (*f)())
{
  o->fn = (f == 0) ? 0 : f;
}

void FUN_002e7d60(Obj *arg0)
{
  Sub *s = &arg0->s;
  void (*v)();
  f32 t = (50.0f - arg0->s.b) / 50.0f;
  FUN_002e70e0(s, t);
  if ((*D_00492FCE | *D_00493086) & 8)
  {
    s->b = 50.0f * t;
    setfn(arg0, FUN_002e7c20);
    return;
  }
  s->b = s->b - D_004703BC;
  if (s->b <= 0.0f)
  {
    s->b = 120.0f;
    setfn(arg0, FUN_002e7cb0);
  }
}
