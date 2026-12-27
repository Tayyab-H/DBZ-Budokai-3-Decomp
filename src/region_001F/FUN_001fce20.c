#include "m2c_prelude.h"
#include "vector_math.h"
typedef union {u128 align;f32 f[4];} CollisionVector;
typedef struct CollisionSphere {CollisionVector center;f32 radius;} CollisionSphere;
typedef struct CollisionSegment {CollisionVector start,end;f32 length,radius;} CollisionSegment;
extern s32 D_0051CD28[];
s32 FUN_001fce20(f32 *position, f32 *normal, const CollisionSphere *sphere, const void *unused, const CollisionSegment *segment)
{
  CollisionVector line;
  CollisionVector delta;
  CollisionVector projected;
  f32 scalar;
  f32 dist;
  s32 inbounds;
  if (D_0051CD28[0] == 0)
  {
    return 0;
  }
  {
    CollisionVector *out = &line;
    const CollisionVector *end = &segment->end;
    const CollisionVector *start = &segment->start;
    /* VU0 macro code */
asm volatile {
lqc2 vf1,0(end)
lqc2 vf2,0(start)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(out)
}
  }
  {
    CollisionVector *out = &delta;
    const CollisionVector *point = &sphere->center;
    const CollisionVector *start = &segment->start;
    /* VU0 macro code */
asm volatile {
lqc2 vf1,0(point)
lqc2 vf2,0(start)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(out)
}
  }
  scalar = dot_product_xyz(delta.f, line.f);
  dist = segment->length;
  scale_vector4(scalar / (dist * dist), projected.f, line.f);
  {
    CollisionVector *out = &projected;
    const CollisionVector *start = &segment->start;
    /* VU0 macro code */
asm volatile {
lqc2 vf1,0(out)
lqc2 vf2,0(start)
vadd.xyz vf1,vf1,vf2
sqc2 vf1,0(out)
}
  }
  if (!(distance_between_xyz_points(projected.f, sphere->center.f) <= (sphere->radius + segment->radius)))
  {
    return 0;
  }
  inbounds = 0;
  if (segment->start.f[0] < segment->end.f[0])
  {
    if ((!(projected.f[0] < segment->start.f[0])) && (projected.f[0] <= segment->end.f[0]))
    {
      ++inbounds;
    }
  }
  else
  {
    if ((projected.f[0] <= segment->start.f[0]) && (!(projected.f[0] < segment->end.f[0])))
    {
      ++inbounds;
    }
  }
  if (segment->start.f[1] < segment->end.f[1])
  {
    if ((!(projected.f[1] < segment->start.f[1])) && (projected.f[1] <= segment->end.f[1]))
    {
      ++inbounds;
    }
  }
  else
  {
    if ((projected.f[1] <= segment->start.f[1]) && (!(projected.f[1] < segment->end.f[1])))
    {
      ++inbounds;
    }
  }
  if (segment->start.f[2] < segment->end.f[2])
  {
    if ((!(projected.f[2] < segment->start.f[2])) && (projected.f[2] <= segment->end.f[2]))
    {
      ++inbounds;
    }
  }
  else
  {
    if ((projected.f[2] <= segment->start.f[2]) && (!(projected.f[2] < segment->end.f[2])))
    {
      ++inbounds;
    }
  }
  if (inbounds < 3)
  {
    return 0;
  }
  {
    CollisionVector *out = &line;
    const CollisionVector *p = &projected;
    const CollisionVector *point = &sphere->center;
    /* VU0 macro code */
asm volatile {
lqc2 vf1,0(point)
lqc2 vf2,0(p)
vsub.xyz vf1,vf1,vf2
sqc2 vf1,0(out)
}
  }
  normalize_vector3_in_place(line.f);
  scalar = segment->radius;
  {
    CollisionVector *src = &line;
    /* VU0 macro code */
asm volatile {
lqc2 vf1,0(src)
sqc2 vf1,0(normal)
}
    scale_vector4(scalar, line.f, line.f);
  }
  {
    CollisionVector *a = &line;
    CollisionVector *b = &projected;
    /* VU0 macro code */
asm volatile {
lqc2 vf1,0(a)
lqc2 vf2,0(b)
vadd.xyz vf1,vf1,vf2
sqc2 vf1,0(position)
}
  }
  return 1;
}

