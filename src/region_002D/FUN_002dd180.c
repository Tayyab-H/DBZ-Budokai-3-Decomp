#include "m2c_prelude.h"

typedef struct {
  u8 pad0[0x344];
  void *f344;
  u8 pad348[0x354 - 0x348];
  s32 f354;
  u8 pad358[0x388 - 0x358];
  f32 f388;
  f32 f38C;
} Obj;

void FUN_002d9770(f32 *, f32);
extern s8 D_004703F4;
extern Obj *D_00470934;
extern void FUN_002dcc60();

void FUN_002dd180(void)
{
  f32 sp20[4];
  f32 var_f12;
  f32 var_f2;
  Obj *p;
  p = D_00470934;
  {
    u8 *vu_ptr0 = (u8 *) sp20;
    /* VU0 macro code */
asm {
sqc2 vf0, 0(vu_ptr0)
}
  }
  ;
  if (!(p->f38C < 7.0f))
  {
    sp20[0] = ((-380.0f) * (p->f38C - 7.0f)) / 23.0f;
  }
  if (p->f38C < 18.0f)
  {
    var_f12 = 1.0f - (p->f38C / 18.0f);
  }
  else
  {
    var_f12 = 0.0f;
    if (p->f38C && p->f38C)
    {
    }
  }
  FUN_002d9770(sp20, var_f12);
  if (D_004703F4 != 3)
  {
    var_f2 = 1.0f;
  }
  else
  {
    var_f2 = 1.2f;
  }
  p->f38C += var_f2;
  if (!(p->f38C < 30.0f))
  {
    p->f354 = 0;
  }
  if (!(p->f388 <= 95.0f))
  {
    p->f344 = (void *) FUN_002dcc60;
  }
}

