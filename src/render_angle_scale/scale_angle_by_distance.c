#include "m2c_prelude.h"

f32 distance_between_xyz_points(const f32 *, const f32 *);
f32 sinf_0011f4c0(f32 x);

f32 scale_angle_by_distance(const f32 *point, const f32 *origin, f32 fparg0)
{
  f32 dist;
  f32 ang;
  f32 t;
  ang = fparg0;
  dist = distance_between_xyz_points(point, origin);
  ang = ((360.0f * ang) / 6.2831855f) / 45.0f;
  if (dist <= 10.0f)
  {
    return 0.015f * ang;
  }
  if (!(dist < 180.0f))
  {
    return 0.35f * ang;
  }
  t = sinf_0011f4c0(1.5707964f * ((dist - 10.0f) / 170.0f));
  return ((0.015f * (1.0f - t)) + (0.35f * t)) * ang;
}
