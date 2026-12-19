#include "m2c_prelude.h"

typedef struct { u8 b[16]; } __attribute__((aligned(16))) Q;
typedef struct { Q q[3]; } S48;

extern void (*D_0046AC70[])(S48 *);

void FUN_00243de0(int arg0, S48 *arg1)
{
  S48 s;
  s = *arg1;
  if (arg0 >= 0 && arg0 < 9)
  {
    D_0046AC70[arg0](&s);
  }
}
