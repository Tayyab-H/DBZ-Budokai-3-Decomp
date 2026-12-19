#include "m2c_prelude.h"
#include "transform_bounds.h"

s32 push_vu_register_state(const void *);
s32 pop_vu_register_states(u32);
extern s128 D_0047C8D0[4];
extern u32 D_00470414, D_00470418;
extern f32 D_0047042C, D_00470430;

s32 FUN_00133dd0(const f32 position[4], f32 *x, f32 *y, f32 *z)
{
    union { s128 alignment; f32 component[4]; } a;
    f32 *vector;
    f32 nx;
    f32 ny;
    if (is_transform_position_rejected_by_bounds(0, position, 0.0f)) {
        return 0;
    }
    push_vu_register_state(D_0047C8D0);
    vector = a.component;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(position)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
        sqc2 vf1, 0(vector)
    }
    pop_vu_register_states(1u);
    nx = D_0047042C * ((a.component[0] / a.component[3]) - 2048.0f);
    *x = (0.5f * D_0047042C) + nx / (f32)D_00470414;
    ny = D_00470430 * ((a.component[1] / a.component[3]) - 2048.0f);
    *y = (0.5f * D_00470430) + ny / (f32)D_00470418;
    *z = a.component[2] / a.component[3];
    return 1;
}
