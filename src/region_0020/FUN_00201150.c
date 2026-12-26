#include "m2c_prelude.h"
void scale_vector4(f32,f32 *,const f32 *);
typedef union { u128 align; f32 lane[4]; } Vector;
extern const Vector D_0044B900;
extern f32 D_0051D9AC[];
s32 FUN_00201150(u8 *arg0) {
    Vector scaled,initial;
    u8 *config=*(u8 **)(arg0+0x14);
    u8 *node=*(u8 **)(arg0+0x3C);
    u8 *end=arg0+0x44;
    f32 period,half,v,upper;
    while(node!=end) {
        scale_vector4(*D_0051D9AC,scaled.lane,(f32 *)(node+0x20));
        {
            u8 *dst=node+0x10;
            f32 *src=scaled.lane;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(dst)
                lqc2 vf2, 0(src)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(dst)
            }
        }
        {
            u8 *dst=node+0x30; f32 *first=initial.lane; u8 *second=config+0x30;
            u32 bits;
            f32 fraction;
            initial=D_0044B900;
            fraction=*(f32 *)(config+0x40);
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(first)
                lqc2 vf2, 0(second)
                mfc1 bits, fraction
                qmtc2 bits, vf3
                vsub.xyz vf2, vf2, vf1
                vaddax.xyz ACC, vf1, vf0x
                vmaddx.xyz vf1, vf2, vf3x
                sqc2 vf1, 0(dst)
            }
        }
        period=*(f32 *)(config+0x50);
        half=0.5f*period;
        v=*(f32 *)(node+0x10);
        if(v< -half) *(f32 *)(node+0x10)=v+period;
        upper=*(f32 *)(node+0x10); if(!(upper<=half)) *(f32 *)(node+0x10)=upper-period;
        v=*(f32 *)(node+0x14);
        if(v< -half) *(f32 *)(node+0x14)=v+period;
        v=*(f32 *)(node+0x18);
        if(v< -half) *(f32 *)(node+0x18)=v+period;
        upper=*(f32 *)(node+0x18); if(!(upper<=half)) *(f32 *)(node+0x18)=upper-period;
        node=*(u8 **)node;
    }
    return 0;
}


