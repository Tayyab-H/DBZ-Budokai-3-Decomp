#include "m2c_prelude.h"
u32 advance_pseudorandom_state(s32);
void scale_vector4(f32 *, const f32 *, f32);
f32 normalize_vector3_in_place(f32 *);
typedef struct MotionVector4 { f32 x, y, z, w; } MotionVector4;
typedef struct EffectPositionPrefix {
  u8 previous[0x10];
  f32 position[4];
} EffectPositionPrefix;
struct MotionQuaternion;
void motion_axis_angle_to_quaternion(f32, struct MotionQuaternion *, const MotionVector4 *);

static inline void initialize_effect_position(u8 *s0, const u8 *arg0)
{
    u8 *add;
    u8 *src;
    f32 *dst;
    src = *((u8 **) (arg0 + 0x10));
    add = *((u8 **) (arg0 + 0x18));
    dst = ((EffectPositionPrefix *) s0)->position;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(add)
lqc2 vf2, 0(src)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
  }

void FUN_002034f0(u8 *arg0)
{
  union { f32 component[4]; MotionVector4 vector; } axis;
  u8 *s1 = *((u8 **) (arg0 + 8));
  u8 *s0 = *((u8 **) (arg0 + 12));
  *((f32 *) (s0 + 8)) = -(*((f32 *) (s1 + 0x54)));
  *((s32 *) (s0 + 12)) = 0;
  *((s32 *) (s0 + 0x70)) = 0;
  *((s32 *) (s0 + 0x74)) = 0;
  *((f32 *) (s0 + 0x50)) = *((f32 *) (s1 + 0x70));
  *((f32 *) (s0 + 0x54)) = *((f32 *) (s1 + 0x74));
  *((f32 *) (s0 + 0x58)) = *((f32 *) (s1 + 0x78));
  *((f32 *) (s0 + 0x5c)) = *((f32 *) (s1 + 0x7c));
  {
    u8 *dst = s0 + 0x60;
    u8 *src = s1 + 0x90;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  if ((*((f32 *) (s0 + 8))) < 0.0f)
  {
    *((s32 *) (s0 + 12)) |= 1;
  }
  initialize_effect_position(s0, arg0);
  {
    f32 *dst = ((EffectPositionPrefix *) s0)->position;
    u8 *src = s1 + 0x30;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(dst)
lqc2 vf2, 0(src)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
  }
  {
    const f32 *scale_source = *((const f32 **) (arg0 + 0x1c));
    scale_vector4((f32 *) (s0 + 0x20), scale_source, *((f32 *) (s1 + 0x58)));
  }
  {
    u8 *src = *((u8 **) (arg0 + 0x14));
    u8 *dst = s0 + 0x20;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(dst)
lqc2 vf2, 0(src)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
  }
  if ((*((s32 *) (s1 + 8))) & 0x40)
  {
    axis.component[0] = (((f32) (advance_pseudorandom_state(8) & 0xff)) / 255.0f) - 0.5f;
    axis.component[1] = (((f32) (advance_pseudorandom_state(8) & 0xff)) / 255.0f) - 0.5f;
    axis.component[2] = (((f32) (advance_pseudorandom_state(8) & 0xff)) / 255.0f) - 0.5f;
    axis.component[3] = 1.0f;
    normalize_vector3_in_place(axis.component);
    motion_axis_angle_to_quaternion(3.1415927f * (2.0f * (((f32) (advance_pseudorandom_state(8) & 0xff)) / 255.0f)), (struct MotionQuaternion *) (s0 + 0x30), &axis.vector);
  }
  else
  {
    u8 *dst = s0 + 0x30;
    u8 *src = s1 + 0x40;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
  if ((*((s32 *) (s1 + 8))) & 0x80)
  {
    *((f32 *) (s0 + 0x40)) = (((f32) (advance_pseudorandom_state(8) & 0xff)) / 255.0f) - 0.5f;
    *((f32 *) (s0 + 0x44)) = (((f32) (advance_pseudorandom_state(8) & 0xff)) / 255.0f) - 0.5f;
    *((f32 *) (s0 + 0x48)) = (((f32) (advance_pseudorandom_state(8) & 0xff)) / 255.0f) - 0.5f;
    *((f32 *) (s0 + 0x4c)) = 1.0f;
    normalize_vector3_in_place((f32 *) (s0 + 0x40));
    *((f32 *) (s0 + 0x4c)) = *((f32 *) (s1 + 0x6c));
  }
  else
  {
    u8 *dst = s0 + 0x40;
    u8 *src = s1 + 0x60;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  }
}
