#include "m2c_prelude.h"

extern u128 D_0051D9B0[], D_0051D9C0[], D_0051D9D0[];
extern const u128 D_0051D9E0[], D_0051D9F0[], D_0051DA00[];

void FUN_00209c50(void)
{
  u128 *dst = D_0051D9B0;
  const u128 *src;
  src = D_0051D9E0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  src = D_0051D9F0;
  dst = D_0051D9C0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  src = D_0051DA00;
  dst = D_0051D9D0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
}
