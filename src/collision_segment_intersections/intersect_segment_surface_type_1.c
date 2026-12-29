#include "m2c_prelude.h"
#include "vector_math.h"
#include <math.h>
typedef union { f32 v[4]; u128 aligned; } Vec;
typedef struct { Vec base,top; u8 unknown20[8]; f32 radius_squared; } Surface;
typedef struct { Vec delta,flat_end,flat_start,inverse,rotation,axis,span; } Work;
extern s32 D_0051CD28[];
extern float __s_abs(float);
extern void build_half_angle_quaternion(f32 *,const f32 *,const f32 *);
extern void apply_quaternion_sandwich_with_optional_offset(f32 *,const f32 *,const f32 *,const f32 *);
s32 intersect_segment_surface_type_1(f32 *hit,f32 *normal,const f32 *start,const f32 *end,const Surface *surface)
{
    Vec span,axis,rotation,inverse,flat_start,flat_end,delta;
    f32 *dst0;
    const f32 *left0;
    const f32 *right0;
    f32 *dst1;
    f32 *dst2;
    f32 *src2;
    f32 *dst3;
    const f32 *left3;
    const f32 *right3;
    f32 *dst4;
    const f32 *left4;
    const f32 *right4;
    f32 *dst5;
    const f32 *src5;
    f32 *dst6;
    const f32 *src6;
    f32 *dst7;
    const f32 *left7;
    const f32 *right7;
    f32 *dst8;
    const f32 *left8;
    const f32 *right8;
    f32 *dst9;
    const f32 *left9;
    const f32 *right9;

    f32 sy,ey,high,low;
    f32 length,dz,dx,a,b,c,disc,q,root1,root2,nearest,other,sign1,sign2;
    s32 accepted;
    if(!D_0051CD28[0]) return 0;
    {
        dst0=span.v;
        left0=surface->top.v;
        right0=surface->base.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left0)
            lqc2 vf2, 0(right0)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst0)
        }
    }
    {
        dst1=axis.v;
        /* VU0 macro code */
        asm volatile { sqc2 vf0, 0(dst1) }
    }
    axis.v[1]=100.0f;
    build_half_angle_quaternion(rotation.v,axis.v,span.v);
    {
        src2=rotation.v;
        dst2=inverse.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src2)
            vsub.xyz vf1, vf0, vf1
            sqc2 vf1, 0(dst2)
        }
    }
    {
        dst3=flat_start.v;
        left3=start;
        right3=surface->base.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left3)
            lqc2 vf2, 0(right3)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst3)
        }
    }
    {
        dst4=flat_end.v;
        left4=end;
        right4=surface->base.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left4)
            lqc2 vf2, 0(right4)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst4)
        }
    }
    apply_quaternion_sandwich_with_optional_offset(flat_start.v,start,inverse.v,surface->base.v);
    apply_quaternion_sandwich_with_optional_offset(flat_end.v,end,inverse.v,surface->base.v);
    {
        dst5=flat_start.v;
        src5=start;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src5)
            sqc2 vf1, 0(dst5)
        }
    }
    {
        dst6=flat_end.v;
        src6=end;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src6)
            sqc2 vf1, 0(dst6)
        }
    }
    { sy=start[1];ey=end[1];
      if(!(sy<=ey)) { high=sy; low=ey; }
      else { high=ey; low=sy; } }
    if(high<surface->base.v[1] || !(low<=surface->top.v[1])) return 0;
    flat_start.v[1]=0.0f;
    flat_end.v[1]=0.0f;
    {
        dst7=delta.v;
        left7=flat_end.v;
        right7=flat_start.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left7)
            lqc2 vf2, 0(right7)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst7)
        }
    }
    length=length_xyz(delta.v);
    normalize_vector3_in_place(delta.v);
    dx=start[0]-surface->base.v[0];
    dz=start[2]-surface->base.v[2];
    a=delta.v[0]*delta.v[0]+delta.v[2]*delta.v[2];
    b=2.0f*(delta.v[0]*dx+delta.v[2]*dz);
    c=dx*dx+dz*dz-surface->radius_squared;
    disc=b*b-4.0f*a*c;
    if(disc<0.0f) return 0;
    sign1=b<0.0f?-1.0f:1.0f;
    q=-(b+sign1*sqrtf(disc))/2.0f;
    root1=q/a;
    root2=c/q;
    nearest=__s_abs(root1);
    other=__s_abs(root2);
    if(!(nearest<=other)) {
        f32 tmp=root1;
        nearest=other;
        root1=root2;
        root2=tmp;
    }
    accepted=0;
    sign1=root2<0.0f?-1.0f:1.0f;
    sign2=root1<0.0f?-1.0f:1.0f;
    if(sign2==sign1) {
        if(nearest<=length) accepted=1;
    } else {
        accepted=1;
        if(!(root1<0.0f)) root1=root2;
    }
    if(accepted) {
        {
        dst8=delta.v;
        left8=end;
        right8=start;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left8)
            lqc2 vf2, 0(right8)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst8)
        }
    }
        scale_vector4(root1/length,hit,delta.v);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(hit)
            lqc2 vf2, 0(start)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(hit)
        }
        {
        dst9=normal;
        left9=hit;
        right9=surface->base.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left9)
            lqc2 vf2, 0(right9)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst9)
        }
    }
        normal[1]=0.0f;
        normalize_vector3_in_place(normal);
        return 1;
    }
    return 0;
}
