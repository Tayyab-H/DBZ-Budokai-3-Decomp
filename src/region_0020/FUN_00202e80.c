#include "m2c_prelude.h"

void save_vu_matrix_and_load_optional(const void *);
void scale_vector4(f32,f32 *,const f32 *);
typedef struct MotionQuaternion MotionQuaternion;
typedef struct MotionVector4 MotionVector4;
void write_motion_matrix_from_quaternion(f32 *, const MotionQuaternion *, const MotionVector4 *);
typedef struct { f32 v[4]; } V4 __attribute__((aligned(16)));
extern s32 D_003F0800[];
extern f32 D_0051D9AC[];

void FUN_00202e80(u8 *arg0, u8 *arg1, u8 *arg2)
{
  V4 scaled;
  V4 vec;
  f32 dt;
  u8 *target = arg2;
  const u8 *input = arg1;
  dt = *D_0051D9AC;
  {
    u8 *dst = (u8 *)vec.v;
    const u8 *src = input + 0x30;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  if (*((s32 *) (input + 8)) & 2)
  {
    save_vu_matrix_and_load_optional(D_003F0800);
    write_motion_matrix_from_quaternion(0, (const MotionQuaternion *)(arg0 + 0x20), 0);
    {
      u8 *dst = (u8 *) vec.v;
      u8 *src = (u8 *) vec.v;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddz.xyz vf1, vf30, vf1z
sqc2 vf1, 0(dst)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
    }
  }
  scale_vector4(0.5f * (dt * (*(const f32 *)(input+0x40) * dt)), scaled.v, vec.v);
  {
    u8 *dst = (u8 *) (target + 0x10);
    u8 *src = (u8 *) scaled.v;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(dst)
lqc2 vf2, 0(src)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
  }
  scale_vector4(*(const f32 *)(input+0x40)*dt,scaled.v,vec.v);
  {
    u8 *dst = (u8 *) (target + 0x20);
    u8 *src = (u8 *) scaled.v;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(dst)
lqc2 vf2, 0(src)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
  }
}

