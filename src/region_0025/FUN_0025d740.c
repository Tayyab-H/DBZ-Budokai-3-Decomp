#include "m2c_prelude.h"

M2C_UNK FUN_0020dae0();
M2C_UNK retire_tcb_record();
extern s8 D_004703F4;
extern void *D_00470570;

void FUN_0025d740(void *arg0)
{
  u8 *g = D_00470570;
  f32 *p = (f32 *) (((u8 *) arg0) + 0x30);
  s32 busy;
  f32 step;
  f32 t;
  if (g != 0)
  {
    busy = *((s32 *) (g + 0x88EC));
  }
  else
  {
    busy = 0;
  }
  if (busy == 0 && p[2] != (-1.0f))
  {
    if (g != 0)
    {
      step = *((f32 *) (g + 0x88F0));
    }
    else
    {
      step = (D_004703F4 != 3) ? (1.0f) : (1.2f);
    }
    t = p[1] + step;
    p[1] = p[1] + step;
    if (!(t < p[2]))
    {
      retire_tcb_record();
    }
  }
  FUN_0020dae0(*(s32 *)p);
}
