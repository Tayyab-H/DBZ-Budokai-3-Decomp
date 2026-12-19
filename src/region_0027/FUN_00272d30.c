#include "m2c_prelude.h"

typedef struct { s16 x; s16 pad[9]; } E;
typedef struct {
  u8 pad[0x60];
  s32 a;
  s32 b;
  s32 c;
  s32 n;
  u8 pad2[0x10];
  E e[1];
} S;

extern S *D_00470808;

s32 FUN_00272d30(void)
{
  S *p = D_00470808;
  s32 t0 = 0;
  s32 i;
  s32 v1;
  s32 a0;
  if (p->a == 0)
  {
    t0 = p->n;
  }
  else
  {
    for (i = 0; i < D_00470808->n; i++)
    {
      if (p->e[i].x == (p->a - 1))
      {
        t0++;
      }
    }

  }
  if (t0 == 0)
  {
    return 0;
  }
  v1 = t0 - 1;
  if (t0 >= 4)
  {
    v1 = 3;
  }
  i = p->c + 1;
  p->c = i;
  if (v1 < i)
  {
    D_00470808->c = v1;
    if (t0 > (5 - 1))
    {
      a0 = t0 - 4;
      p = D_00470808;
      i = p->b + 1;
      p->b = i;
      if (a0 < i)
      {
        D_00470808->b = a0;
        return 0;
      }
      return 1;
    }
    return 0;
  }
  return 1;
}

