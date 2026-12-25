#include "m2c_prelude.h"
f32 distance_between_xyz_points(const f32 *, const f32 *);
void lookup_phase_sine_cosine(u32 phase, f32 *sine, f32 *cosine);
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct {
    u8 pad0[0x14]; f32 time; u8 pad18[0x50];
    f32 range, wavelength, amplitude, distance_period;
} Wave;
void FUN_0020b1c0(const void *origin, f32 *position, const Wave *wave)
{
  f32 sine;
  f32 cosine;
  Vector first;
  Vector second;
  f32 wavelength;
  f32 amplitude;
  f32 period;
  f32 range;
  f32 time;
  float divisor;
  f32 raw_range;
  f32 distance;
  raw_range = wave->range;
  wavelength = wave->wavelength;
  amplitude = wave->amplitude;
  period = wave->distance_period;
  time = wave->time;
  divisor = 4.0f;
  range = raw_range / divisor;
  {
    f32 *out = first.lane;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(origin)
sqc2 vf1, 0(out)
}
  }
  {
    f32 *out = second.lane;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(position)
sqc2 vf1, 0(out)
}
  }
  distance = distance_between_xyz_points(first.lane, second.lane);
  if (wavelength == 0.0f)
  {
    wavelength = 0.001f;
  }
  if (period == 0.0f)
  {
    period = 0.001f;
  }
  if (!(distance < (2.0f * range)))
  {
    range = 0.0f;
  }
  else
  {
    if (!(distance < range))
    {
      range = range / (0.1f + distance);
    }
    else
    {
      range = 1.0f;
    }
  }
  lookup_phase_sine_cosine((u32) ((s32) ((s16) ((s32) ((32768.0f * ((time / wavelength) - (distance / period))) / 3.1415927f)))), &sine, &cosine);
  position[2] = cosine * (sine * ((2.0f * range) * amplitude));
}


