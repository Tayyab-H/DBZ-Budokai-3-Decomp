#include "common.h"
typedef union {u128 align;f32 v[4];} Vec;
extern u8 *D_00470570;
extern f32 sqrtf(f32);
f32 measure_maximum_context_planar_distance(u8 *actor)
{
    u8 *base=D_00470570;
    f32 maximum=0.0f;
    Vec vec;
    s32 i;
    if(actor) {
        Vec *out;
        u8 *pos;
        f32 zero;
        i=0; out=&vec; pos=actor+0x650; zero=maximum;
        for(;i<*(s32 *)(base+0x88D8);i++) {
            u8 *other=base+i*0x2020+0x830;
            if(actor!=other) {
                u8 *otherpos=other+0x650;
                f32 distance;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(pos)
                    lqc2 vf2, 0(otherpos)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(out)
                }
                distance=sqrtf(vec.v[0]*vec.v[0]+vec.v[2]*vec.v[2]);
                vec.v[1]=zero;
                if(maximum<distance) maximum=distance;
            }
        }
    } else {
        Vec *out;
        u8 *pos;
        u8 *otherpos;
        pos=base+0xE80; otherpos=base+0x2EA0; out=&vec;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(pos)
            lqc2 vf2, 0(otherpos)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
        maximum=sqrtf(vec.v[0]*vec.v[0]+vec.v[2]*vec.v[2]);
    }
    return maximum;
}
