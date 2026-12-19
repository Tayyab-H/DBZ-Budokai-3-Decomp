#include "m2c_prelude.h"
typedef struct {
    u8 pad_0[0x30];
    f32 v30[4];
    f32 v40[4];
    u8 pad_50[0x4];
    f32 unk_54;
    f32 unk_58;
} A8;
typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;
    s32 unk_C;
    f32 v10[4];
    f32 v20[4];
    f32 v30[4];
} AC;
typedef struct {
    u8 pad_0[0x8];
    A8 *unk_8;
    AC *unk_C;
    u8 *unk_10;
    u8 *unk_14;
    u8 *unk_18;
    const f32 *unk_1C;
} A0;

#include "vector_math.h"

void FUN_00207cc0(A0 *arg0)
{
  A8 *s1;
  AC *s0;
  s1 = arg0->unk_8;
  s0 = arg0->unk_C;
  s0->unk_8 = -s1->unk_54;
  s0->unk_C = 0;
  {
    u8 *a;
    u8 *b = arg0->unk_10;
    u8 *d = (u8 *)s0->v10;
    a = arg0->unk_18;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(a)
lqc2 vf2, 0(b)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(d)
}
  }
  {
    u8 *d = (u8 *)s0->v10;
    u8 *b = (u8 *)s1->v30;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(d)
lqc2 vf2, 0(b)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(d)
}
  }
  {
    const f32 *direction = arg0->unk_1C;
    f32 scale = s1->unk_58;
    scale_vector4(scale, s0->v20, direction);
  }
  {
    u8 *b = arg0->unk_14;
    u8 *d = (u8 *)s0->v20;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(d)
lqc2 vf2, 0(b)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(d)
}
  }
  {
    u8 *d = (u8 *)s0->v30;
    u8 *a = (u8 *)s1->v40;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(a)
sqc2 vf1, 0(d)
}
  }
}
