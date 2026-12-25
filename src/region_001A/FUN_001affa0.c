#include "m2c_prelude.h"

extern void set_render_animation_time_scale(f32);
extern void thunk_FUN_002361f0_001e9930(void);
extern void (*D_00468310[])(void);
extern u8 *D_00470570;
extern f32 D_0051D9A8[], D_0051D9AC[];
#define F32(p,o) (*(f32 *)((p)+(o)))
#define S32(p,o) (*(s32 *)((p)+(o)))
#define S16(p,o) (*(s16 *)((p)+(o)))
#define S8(p,o) (*(s8 *)((p)+(o)))
void FUN_001affa0(void)
{
    u8 *base = D_00470570;
    s32 i;            /* controller ordinal */
    u8 *p;            /* current controller block */
    s32 count;        /* run-time controller count */
    f32 value, next;
    s8 state;
    if (S32(base,0x88EC) == 0) {
        F32(base,0x8914) += F32(base,0x88F0);
        if (!S8(base,0x8AB2)) F32(base,0x8918) += F32(base,0x88F0);
    }
    D_00468310[S32(base,0x88F8)]();
    *D_0051D9A8 = F32(base,0x88F4);
    *D_0051D9AC = F32(base,0x88F4) / 60.0f;
    set_render_animation_time_scale(F32(base,0x88F4));
    count = S32(base,0x88D8);
    value = F32(base,0x20D0);
    i = 1;
    if (count > 1) {
        p = base + 0x2020;
        do {
            next = F32(p,0x20D0);
            value = value < next ? value : next;
            ++i;
            p += 0x2020;
        } while (i < count);
    }
    F32(base,0x88F0) = value * F32(base,0x88F4);
    S8(base,0x8AB0) = 0;
    if (S16(base,0x7E2) == 3) {
        state = S8(D_00470570,0x8978);
        if (state != S8(base,0x8AB5)) {
            S8(base,0x8AB5) = state;
            thunk_FUN_002361f0_001e9930();
        }
    }
}
