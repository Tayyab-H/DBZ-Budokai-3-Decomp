#include "m2c_prelude.h"

typedef struct { f32 a, b, c, d; } V4;
typedef struct { V4 x, y; } M2;
typedef void (*Fn)(M2 *);
extern Fn D_0046A3E0[];

void FUN_0021afe0(s32 arg0, M2 *arg1)
{
  M2 m;
  M2 *p = &m;
  *p = *arg1;
  if (arg0 >= 0 && arg0 < 11)
  {
    D_0046A3E0[arg0](p);
  }
}
