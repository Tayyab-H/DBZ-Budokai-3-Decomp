#include "m2c_prelude.h"

void FUN_0020ea70(s32);
void retire_tcb_record(unsigned int);
extern s8 D_004703F4;
extern u8 *D_00470570;

void FUN_0025e1a0(void *arg0)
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
  if (busy != 0)
  {
    return;
  }
  if (p[2] != (-1.0f))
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
      retire_tcb_record((unsigned int)arg0);
    }
  }
  FUN_0020ea70(*(s32 *)p);
}
