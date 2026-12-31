#include "m2c_prelude.h"
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct { f32 value[4]; s32 c,b,a; } Input;
void FUN_002a0b70(s32,s32,s32,s32);
s32 FUN_002a4620(void *unused, void *arg1) {
    f32 original_w;
    f32 x;
    f32 y;
    u32 bx;
    f32 z;
    f32 w_input;
    u32 by;
    u32 bz;
    f32 offset_zero;
    Vector v;
    Input *p;
    u32 bw;
    s32 a;
    f32 w;
    s32 b;
    f32 *vp;
    s32 c;
    w=1.0f;
    p=*(Input **)((u8 *)arg1+0x2C);
    offset_zero=0.0f;
    vp=v.lane;
    w_input=p->value[3];
    a=p->a;
    b=p->b;
    x=p->value[2];
    c=p->c;
    y=p->value[1];
    z=p->value[0];
    original_w=w_input;
    w=original_w-w;
    v.lane[3]=1.0f;
    v.lane[0]=x;
    v.lane[1]=y;
    v.lane[2]=z;
    /* VU0 macro code */
    asm volatile {
        mfc1 bw, w
        mfc1 bx, offset_zero
        mfc1 by, offset_zero
        mfc1 bz, offset_zero
        lqc2 vf5, 0(vp)
        qmtc2 bx, vf1
        qmtc2 by, vf2
        qmtc2 bz, vf3
        qmtc2 bw, vf4
        vaddx.x vf5, vf5, vf1x
        vaddx.y vf5, vf5, vf2x
        vaddx.z vf5, vf5, vf3x
        vaddx.w vf5, vf5, vf4x
        sqc2 vf5, 0(vp)
    }
    FUN_002a0b70(a,b,c,(s32)v.lane);
    return 1;
}



