#include "m2c_prelude.h"
typedef union {u128 alignment; f32 f[4];} Vec;
extern void FUN_00136e80(u32,const void *,s32,u64,u64);
extern void append_vu_transform_packet(f32 *);
extern void flush_render_packet_batch(void);
extern void FUN_0012f2c0(void);
void FUN_002a3b50(const Vec *position) {
    Vec second,first,rgba;
    s32 i;
    {Vec *out=&first;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(position)
                   sqc2 vf1,0(out)}
    }
    {Vec *out=&second;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(position)
                   sqc2 vf1,0(out)}
    }
    {
        f32 dx=600.0f,dy=60.0f,dz=0.0f;
        s32 bx,by,bz;
        Vec *out=&second;
        /* VU0 macro code */
        asm volatile {
            mfc1 bx,dx
            mfc1 by,dy
            mfc1 bz,dz
            lqc2 vf4,0(out)
            qmtc2 bx,vf1
            qmtc2 by,vf2
            qmtc2 bz,vf3
            vaddx.x vf4,vf4,vf1x
            vaddx.y vf4,vf4,vf2x
            vaddx.z vf4,vf4,vf3x
            sqc2 vf4,0(out)
        }
    }
    for(i=0;i<3;i++) rgba.f[i]=0.0f;
    rgba.f[3]=1.0f;
    FUN_00136e80(0x100,rgba.f,0,0,0);
    append_vu_transform_packet(first.f);
    append_vu_transform_packet(second.f);
    flush_render_packet_batch();
    FUN_0012f2c0();
}
