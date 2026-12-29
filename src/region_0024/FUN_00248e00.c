#include "m2c_prelude.h"
typedef union {u128 align;f32 f[4];} Vec;
typedef struct {f32 x,y,z,w;} FourFloats;
typedef struct {u8 pad00[0x660];Vec position;} Partner;
typedef struct {u8 pad00[0x1354];Partner *partner;u8 pad1358[0x44C];s16 angle;} Actor;
typedef struct {u8 pad00[0xE0];s16 mode;} Descriptor;
extern const FourFloats D_004502E0;
extern u32 advance_pseudorandom_state(s32);
extern f32 length_xyz(const f32 *);
extern void normalize_vector3_in_place(f32 *);
extern double MEM_Copy_0011f620(double,double);
extern void motion_float_angles_to_quaternion(f32 *,f32,f32,f32);
void FUN_00248e00(f32 *output, const Vec *position, const Actor *actor, const Descriptor *desc)
{
  double heading;
  f32 horizontal;
  Vec diff;
  Vec offset;
  FourFloats standard;
  f32 y;
  f32 length;
  Vec *out_copy;
  f32 pitch;
  f32 pitch_copy;
  f32 random_bits;
  float yaw;
  standard = D_004502E0;
  if (desc->mode == 1)
  {
    f32 random;
    {
      const Vec *in = &actor->partner->position;
      Vec *out = &offset;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(in)
sqc2 vf1,0(out)
}
    }
    random_bits = (f32) advance_pseudorandom_state(32);
    random = random_bits / 4294967296.0f;
    offset.f[0] = offset.f[0] + (30.0f * (0.5f - random));
    random = ((f32) advance_pseudorandom_state(32)) / 4294967296.0f;
    offset.f[2] = offset.f[2] + (30.0f * (0.5f - random));
    {
      const Vec *in = &offset;
      Vec *out = &diff;
      out_copy = out;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(in)
lqc2 vf2,0(position)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(out)
}
      y = diff.f[1];
      diff.f[1] = 0.0f;
      length = length_xyz(diff.f);
      pitch = (f32) (-MEM_Copy_0011f620((double) y, (double) length));
      normalize_vector3_in_place(diff.f);
    }
    heading = MEM_Copy_0011f620((double) diff.f[2], (double) diff.f[0]) - 1.5707963705062866;
    ;
    {
      f32 roll = (f32) heading;
      yaw = 3.1415927f * ((f32) actor->angle);
      motion_float_angles_to_quaternion(output, pitch_copy = pitch, yaw / 32768.0f, roll);
    }
  }
  else
  {
    {
      const Vec *in = &actor->partner->position;
      Vec *out = &diff;
      /* VU0 macro code */
asm volatile {
lqc2 vf1,0(in)
lqc2 vf2,0(position)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(out)
}
    }
    y = diff.f[1];
    diff.f[1] = 0.0f;
    length = length_xyz(diff.f);
    horizontal = length;
    pitch = (f32) (-MEM_Copy_0011f620((double) y, (double) horizontal));
    motion_float_angles_to_quaternion(output, pitch, (3.1415927f * ((f32) actor->angle)) / 32768.0f, 0.0f);
  }
}



