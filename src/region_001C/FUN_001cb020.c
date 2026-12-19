#include "m2c_prelude.h"

void retire_tcb_record(void *);
extern u8 *D_00470570;

typedef struct T T; struct T { s32 n; f32 lim; void (*fn)(u8 *, u8 *, T *); };

void FUN_001cb020(u8 *arg0, u8 *arg1)
{
  u8 *g = D_00470570;
  T *t = (T *)(arg0 + 0x30);
  if (*(s32 *)(g + 0x188EC - 0x10000) == 0)
  {
    t->n++;
    if (!((f32)t->n * *(f32 *)(g + 0x88F0) < t->lim))
    {
      t->fn(arg0, g, t);
      retire_tcb_record(arg0);
    }
  }
}
