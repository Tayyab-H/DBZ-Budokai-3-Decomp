#include "m2c_prelude.h"

typedef union { u128 align; f32 v[4]; u32 bits[4]; } V4;
void FUN_0020d400(V4 *, const void *, u32);
void FUN_00249100(V4 *, float);
u32 advance_pseudorandom_state(s32);
void apply_quaternion_transform_to_vu_matrix(const V4 *, const void *);
f32 normalize_vector3_in_place(f32 [4]);
void save_vu_matrix_and_load_optional(const void *);
extern s32 D_003F0800[];
extern u8 *D_0046FE4C;
extern u8 *D_00470570;

static inline s32 get8944(void)
{
  if (D_00470570 != 0)
    return *((s16 *) (D_00470570 + 0x8944));
  return 0;
}

void FUN_002499a0(u8 *arg0, const V4 *arg1, u8 *arg2, u8 *arg3)
{
  V4 sp50;
  V4 sp40;
  int var_v0;
  u32 temp_hi;
  if ((*((s16 *) (((s8 *) arg3) + 0x1A))) != 0)
  {
    var_v0 = get8944();
    if (((var_v0 != 0) && ((*((s16 *) (((s8 *) arg3) + 0xE0))) == 1)) && ((*((s16 *) (((s8 *) D_0046FE4C) + 0x914))) != 0))
    {
      temp_hi = advance_pseudorandom_state(5) % 21U;
      FUN_0020d400(&sp40, *(const void **)(arg2 + 0x1354), temp_hi);
      *((u32 *) (((s8 *) D_0046FE4C) + 0x910)) = temp_hi;
    }
    else
    {
      FUN_0020d400(&sp40, *(const void **)(arg2 + 0x1354), *((u32 *) (((s8 *) arg3) + 0xE8)));
    }
    {
      u8 *vu_ptr0 = (u8 *) (&sp40);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(arg1)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(arg0)
}
    }
    normalize_vector3_in_place(((V4 *)arg0)->v);
    return;
  }
  FUN_00249100(&sp50, 30.0f);
  ((V4 *)arg0)->bits[0] = 0;
  ((V4 *)arg0)->bits[1] = 0;
  ((V4 *)arg0)->bits[2] = 0x3F800000u;
  ((V4 *)arg0)->bits[3] = 0x3F800000u;
  save_vu_matrix_and_load_optional(D_003F0800);
  apply_quaternion_transform_to_vu_matrix(&sp50, 0);
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg0)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddz.xyz vf1, vf30, vf1z
sqc2 vf1, 0(arg0)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
}
