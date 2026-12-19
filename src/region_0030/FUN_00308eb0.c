#include "m2c_prelude.h"
#include "dialog_tables.h"

s8 FUN_0027daa0(void *);
s8 FUN_0027dab0(void *);
s16 FUN_0027dad0(void *);
s16 FUN_0027dae0(void *);
void FUN_0027db20(void *);
typedef struct { u8 pad[0xB8]; } Entry;
extern Entry D_00492FCE[];
extern void FUN_00308da0(u8 *);
extern void FUN_00308e40(void *);

typedef struct { void *a0; u8 pad[4]; u8 *a8; u8 pad2; u8 d; u8 e; } Sub;
typedef struct { u8 pad[0x1c]; void (*fn)(); u8 pad2[0x10]; Sub s; } Obj;

void FUN_00308eb0(Obj *arg0)
{
  Sub *s = &arg0->s;
  if (FUN_0027daa0(s->a0) == 1)
  {
    void (*f)();
    *((s->a8 + s->d) + 0x11) = 1;
    f = FUN_00308e40;
    if (f == 0) f = 0;
    else f = FUN_00308e40;
    arg0->fn = f;
  }
  else
  {
    D_005C4126[s->d] = FUN_0027dae0(s->a0);
    D_005C412A[s->d] = FUN_0027dad0(s->a0);
    if (FUN_0027dab0(s->a0) != 5)
    {
      if (*(u16 *)&D_00492FCE[s->d] & 0x300)
      {
        s->e = 1;
        D_005C4122[s->d] = 1;
        FUN_0027db20(s->a0);
        {
          void (*g)() = FUN_00308da0;
          if (!g) g = 0;
          arg0->fn = g;
        }
      }
    }
  }
}
