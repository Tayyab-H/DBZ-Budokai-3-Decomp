#include "m2c_prelude.h"

extern u8 D_0051D9B0[], D_0051D9C0[], D_0051D9D0[];
extern u8 D_0051D9E0[], D_0051D9F0[], D_0051DA00[];
void FUN_00209e50(const void *matrix);

void FUN_00209d20(const void *matrix)
{
  u8 *dst = D_0051D9E0;
  u8 *src = D_0051D9B0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  src = D_0051D9C0;
  dst = D_0051D9F0;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  src = D_0051D9D0;
  dst = D_0051DA00;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  FUN_00209e50(matrix);
}
