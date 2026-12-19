#include "m2c_prelude.h"
#include "collision_height_query.h"
typedef union { u128 aligned; f32 f[4]; } QueryVector;
extern s32 D_0051CCE0[];
extern u8 *D_00470570;
s32 FUN_002ce630(CollisionHeightQueryContext *context, f32 x, f32 z)
{
    QueryVector local;
    D_0051CCE0[0] = 0;
    {
    QueryVector *zero_out = &local;
    /* VU0 macro code */
    asm volatile {
        sqc2 vf0, 0(zero_out)
    }
    }
    {
    QueryVector *out = &local;
    const f32 *matrix_pos = *(const f32 **)(D_00470570 + 0x264);
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(matrix_pos)
        sqc2 vf1, 0(out)
    }
    }
    query_collision_height(x - local.f[0], z - local.f[2], context);
    D_0051CCE0[0] = 1;
    return 1;
}
