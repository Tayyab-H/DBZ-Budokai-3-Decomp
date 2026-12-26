#include "m2c_prelude.h"
extern f32 D_0051D9B0[],D_0051D9C0[],D_0051D9C4[],D_0051D9C8[],D_0051D9CC[];
extern f32 D_0051D9D0[],D_0051D9D4[],D_0051D9D8[],D_0051D9DC[],D_0051D9E0[],D_0051D9F0[],D_0051DA00[];
typedef union { u128 align; f32 lane[4][4]; } Matrix;
void FUN_00209d70(const void *arg0) {
    Matrix matrix;
    f32 *dst; f32 *src;
    f32 *stack;
    dst=D_0051D9E0;
    src=D_0051D9B0;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    src=D_0051D9C0;
    dst=D_0051D9F0;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    src=D_0051D9D0;
    dst=D_0051DA00;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    stack=&matrix.lane[0][0];
    /* VU0 macro code */
    asm volatile {
        sqc2 vf28, 0(stack)
        sqc2 vf29, 16(stack)
        sqc2 vf30, 32(stack)
        sqc2 vf31, 48(stack)
    }
    src=D_0051D9B0;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(arg0)
        sqc2 vf1, 0(src)
    }
    { f32 w1=1.0f,w2=1.0f; f32 y0=matrix.lane[0][1]; *D_0051D9CC=w1; *D_0051D9DC=w2; *D_0051D9C0=y0; }
    *D_0051D9C4=matrix.lane[1][1];
    *D_0051D9C8=matrix.lane[2][1];
    *D_0051D9D0=matrix.lane[0][0];
    *D_0051D9D4=matrix.lane[1][0];
    *D_0051D9D8=matrix.lane[2][0];
}



