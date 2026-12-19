#include "m2c_prelude.h"

extern u8 D_0051D9B0[], D_0051D9C0[], D_0051D9D0[];
extern u8 D_0051D9E0[], D_0051D9F0[], D_0051DA00[];

void FUN_00209ca0(u8 *a, u8 *b, u8 *c)
{
  u8 *dst;
  u8 *src;
  dst = D_0051D9E0;
  src = D_0051D9B0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  dst = D_0051D9F0;
  src = D_0051D9C0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  dst = D_0051DA00;
  src = D_0051D9D0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  src = D_0051D9B0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(a)
sqc2 vf1, 0(src)
}
  src = D_0051D9C0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(b)
sqc2 vf1, 0(src)
}
  src = D_0051D9D0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(c)
sqc2 vf1, 0(src)
}
}
