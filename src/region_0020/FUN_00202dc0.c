#include "m2c_prelude.h"

void save_vu_matrix_and_load_optional(const void *);
void scale_vector4(f32, f32 *, const f32 *);
typedef struct MotionQuaternion MotionQuaternion;
typedef struct MotionVector4 MotionVector4;
void write_motion_matrix_from_quaternion(f32 *, const MotionQuaternion *, const MotionVector4 *);
extern s32 D_003F0800[];
extern f32 D_0051D9AC[];

typedef struct { f32 v[4]; } V4 __attribute__((aligned(16)));

void FUN_00202dc0(u8 *arg0, u8 *arg1, u8 *arg2)
{
  V4 sp40;
  f32 global_step=*D_0051D9AC;
  u8 *input=arg1;
  f32 local_step=*(f32 *)(input+0x40);
  scale_vector4(local_step*global_step,sp40.v,(const f32*)(input+0x30));
  if (*(s32 *)(input + 8) & 2)
  {
    save_vu_matrix_and_load_optional(D_003F0800);
    write_motion_matrix_from_quaternion(0, (const MotionQuaternion *)(arg0 + 0x20), 0);
    {
      u8 *vu_ptr0 = (u8 *) (&sp40);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddz.xyz vf1, vf30, vf1z
sqc2 vf1, 0(vu_ptr0)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
    }
  }
  {
    u8 *temp_a0 = arg2 + 0x10;
    u8 *vu_ptr0 = (u8 *) (&sp40);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_a0)
lqc2 vf2, 0(vu_ptr0)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_a0)
}
  }
}

