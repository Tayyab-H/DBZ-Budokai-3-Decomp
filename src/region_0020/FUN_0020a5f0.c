#include "m2c_prelude.h"
typedef union {u128 q;f32 f[4];} Vector;
typedef struct {u8 pad00[0x20];Vector out[4],first[4],second[4];f32 duration,remaining;u8 padE8[8];} Transition;
extern Transition D_005687D0[];
extern f32 D_0051D9A8[];
s32 FUN_0020a5f0(s32 slot) {
    Transition *entry=&D_005687D0[slot];
    f32 time=entry->remaining;
    f32 amount;
    Vector *out,*first,*second;
    if(time<0.0f) return 1;
    amount=1.0f-time/entry->duration;
    out=entry->out;first=entry->first;second=entry->second;
    entry->remaining=time-*D_0051D9A8;
    {
        Vector *dest=out;
        const Vector *from=first;
        const Vector *to=second;
        u32 bits;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(from)
        lqc2 vf2,0(to)
        mfc1 bits,amount
        qmtc2 bits,vf3
        vsub.xyzw vf2,vf2,vf1
        vaddax.xyzw acc,vf1,vf0x
        vmaddx.xyzw vf2,vf2,vf3x
        sqc2 vf2,0(dest)
    }
    }
    {
        Vector *dest=out+1;
        const Vector *from=first+1;
        const Vector *to=second+1;
        u32 bits;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(from)
        lqc2 vf2,0(to)
        mfc1 bits,amount
        qmtc2 bits,vf3
        vsub.xyzw vf2,vf2,vf1
        vaddax.xyzw acc,vf1,vf0x
        vmaddx.xyzw vf2,vf2,vf3x
        sqc2 vf2,0(dest)
    }
    }
    {
        Vector *dest=out+2;
        const Vector *from=first+2;
        const Vector *to=second+2;
        u32 bits;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(from)
        lqc2 vf2,0(to)
        mfc1 bits,amount
        qmtc2 bits,vf3
        vsub.xyzw vf2,vf2,vf1
        vaddax.xyzw acc,vf1,vf0x
        vmaddx.xyzw vf2,vf2,vf3x
        sqc2 vf2,0(dest)
    }
    }
    {
        Vector *dest=out+3;
        const Vector *from=first+3;
        const Vector *to=second+3;
        u32 bits;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(from)
        lqc2 vf2,0(to)
        mfc1 bits,amount
        qmtc2 bits,vf3
        vsub.xyzw vf2,vf2,vf1
        vaddax.xyzw acc,vf1,vf0x
        vmaddx.xyzw vf2,vf2,vf3x
        sqc2 vf2,0(dest)
    }
    }
    return 0;
}
