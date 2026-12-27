#include "m2c_prelude.h"
typedef union {u128 q;f32 f[4];} Vector;
typedef struct {Vector origin,dir,up,side;} Frame;
extern f32 __s_abs(f32);
extern f32 normalize_xyz_copy_and_return_length(f32 *,const f32 *);
extern f32 dot_product_xyz(const f32 *,const f32 *);
void build_view_matrix_from_direction(f32 destination[16],const f32 direction[4]) {
    Frame frame;
    normalize_xyz_copy_and_return_length(frame.dir.f,direction);
    {
        Vector *p=&frame.dir;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(p)
                      vsub.xyz vf1,vf0,vf1
                      sqc2 vf1,0(p)}
    }
    frame.side.f[0]=__s_abs(frame.dir.f[0]);
    frame.side.f[1]=__s_abs(frame.dir.f[1]);
    frame.side.f[2]=__s_abs(frame.dir.f[2]);
    frame.side.f[3]=1.0f;
    if(frame.side.f[0]<=frame.side.f[1] && frame.side.f[0]<=frame.side.f[2]) {
        frame.side.f[0]=1.0f;frame.side.f[1]=0.0f;frame.side.f[2]=0.0f;
    } else if(frame.side.f[1]<=frame.side.f[2]) {
        frame.side.f[0]=0.0f;frame.side.f[1]=1.0f;frame.side.f[2]=0.0f;
    } else {
        frame.side.f[0]=0.0f;frame.side.f[1]=0.0f;frame.side.f[2]=1.0f;
    }
    {
        Vector *out=&frame.side;
        Vector *first=&frame.dir;
        Vector *second=&frame.side;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(first)
                      lqc2 vf2,0(second)
                      vopmula.xyz acc,vf1,vf2
                      vopmsub.xyz vf1,vf2,vf1
                      sqc2 vf1,0(out)}
    }
    {
        Vector *out=&frame.up;
        Vector *first=&frame.dir;
        Vector *second=&frame.side;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(first)
                      lqc2 vf2,0(second)
                      vopmula.xyz acc,vf1,vf2
                      vopmsub.xyz vf1,vf2,vf1
                      sqc2 vf1,0(out)}
    }
    {
        Vector *p=&frame.origin;
        /* VU0 macro code */
        asm volatile {sqc2 vf31,0(p)}
    }
    {
        Vector *out=&frame.origin;
        Vector *first=&frame.origin;
        Vector *second=&frame.dir;
        f32 one=1.0f;
        f32 distance=1000.0f;
        u32 one_bits,distance_bits;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(first)
                      lqc2 vf2,0(second)
                      mfc1 one_bits,one
                      mfc1 distance_bits,distance
                      qmtc2 one_bits,vf3
                      qmtc2 distance_bits,vf4
                      vmulax.xyz acc,vf1,vf3x
                      vmaddx.xyz vf1,vf2,vf4x
                      sqc2 vf1,0(out)}
    }
    destination[0]=frame.side.f[0];destination[1]=frame.up.f[0];destination[2]=frame.dir.f[0];destination[3]=0.0f;
    destination[4]=frame.side.f[1];destination[5]=frame.up.f[1];destination[6]=frame.dir.f[1];destination[7]=0.0f;
    destination[8]=frame.side.f[2];destination[9]=frame.up.f[2];destination[10]=frame.dir.f[2];destination[11]=0.0f;
    destination[12]=-dot_product_xyz(frame.origin.f,frame.side.f);
    destination[13]=-dot_product_xyz(frame.origin.f,frame.up.f);
    destination[14]=-dot_product_xyz(frame.origin.f,frame.dir.f);
    destination[15]=1.0f;
}
