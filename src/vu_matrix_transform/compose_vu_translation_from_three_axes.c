#include "m2c_prelude.h"

void compose_vu_translation_from_three_axes(f32 fparg0, f32 fparg1, f32 fparg2)
{
  s32 t0;
  s32 t1;
  s32 t2;
  /* VU0 macro code */
asm {
 mfc1 t0, fparg0
 mfc1 t1, fparg1
 mfc1 t2, fparg2
qmtc2 t0, vf1
qmtc2 t1, vf2
qmtc2 t2, vf3
vmulax.xyzw acc, vf28, vf1x
vmaddax.xyzw acc, vf29, vf2x
vmaddax.xyzw acc, vf30, vf3x
vmaddw.xyzw vf31, vf31, vf0w
}
}

