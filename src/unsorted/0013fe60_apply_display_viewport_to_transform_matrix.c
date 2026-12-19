#include "m2c_prelude.h"
extern f32 D_0047042C, D_00470430;
#define WIDTH (*(volatile f32 *)&D_0047042C)
#define HEIGHT (*(volatile f32 *)&D_00470430)
typedef struct { f32 m[40]; } ViewMatrices;
void apply_display_viewport_to_transform_matrix(void *context, const float viewport[4])
{
    f32 *m = ((ViewMatrices *)context)->m;
    const u8 *prepared = (const u8 *)context + 0x40;
    const volatile f32 *v = viewport;
    f32 width, height, mid_x, mid_y;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(prepared)
        lqc2 vf2, 0x10(prepared)
        lqc2 vf3, 0x20(prepared)
        lqc2 vf4, 0x30(prepared)
        sqc2 vf1, 0(m)
        sqc2 vf2, 0x10(m)
        sqc2 vf3, 0x20(m)
        sqc2 vf4, 0x30(m)
    }
    width = v[2] - v[0];
    height = v[3] - v[1];
    mid_x = 0.5f * (v[2] + v[0]);
    mid_y = 0.5f * (v[3] + v[1]);
    m[12] -= mid_x;
    m[13] -= mid_y;
    m[36] = WIDTH / width;
    m[37] = HEIGHT / height;
    if (width != 0.0f) width = (WIDTH - 2.0f) / width;
    else width = 1.0f;
    if (height != 0.0f) height = (HEIGHT - 2.0f) / height;
    else height = 1.0f;
    m[38] = WIDTH;
    m[39] = HEIGHT;
    m[0] *= width; m[4] *= width; m[8] *= width; m[12] *= width;
    m[1] *= height; m[5] *= height; m[9] *= height; m[13] *= height;
}
