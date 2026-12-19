#include "m2c_prelude.h"

#include "vector_math.h"

extern s32 D_0051CD28[];

s32 FUN_001fccc0(f32 *out, f32 *normal, const f32 *point, const f32 *unused_motion, const f32 *shape)
{
    f32 vec[4];
    f32 height;
    f32 radius;

    if (!D_0051CD28[0]) {
        return 0;
    }
    if (!(point[1] <= shape[5]) || point[1] < shape[1]) {
        return 0;
    }
    vec[0] = point[0] - shape[4];
    vec[1] = 0.0f;
    vec[2] = point[2] - shape[6];
    vec[3] = 1.0f;
    height = shape[5] - point[1];
    radius = (shape[9] * height) / shape[8];
    if (!(length_xyz(vec) <= radius + point[4])) {
        return 0;
    }

    normalize_vector3_in_place(vec);
    {
        f32 *src = vec;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            sqc2 vf1, 0(normal)
        }
    }
    scale_vector4(radius, vec, vec);
    {
        f32 *src = vec;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(src)
            lqc2 vf2, 0(shape)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
    }
    out[1] = shape[8] - height;
    return 1;
}
