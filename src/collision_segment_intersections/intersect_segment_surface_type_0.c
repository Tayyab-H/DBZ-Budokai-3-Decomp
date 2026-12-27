#include "m2c_prelude.h"
#include <math.h>
typedef struct SurfaceSphere { f32 center[4]; u8 pad[4]; f32 radius_term; } SurfaceSphere;
extern s32 D_0051CD28[];
extern f32 dot_product_xyz(const f32 *,const f32 *);
extern f32 length_xyz(const f32 *);
extern f32 normalize_vector3_in_place(f32 *);
extern f32 squared_length_xyz(const f32 *);
extern void scale_vector4(f32,f32 *,const f32 *);
extern f32 __s_abs(f32);
s32 intersect_segment_surface_type_0(f32 *point,f32 *normal,const f32 *start,const f32 *end,const SurfaceSphere *sphere)
{
    f32 direction[4] __attribute__((aligned(16)));
    f32 delta[4] __attribute__((aligned(16)));
    f32 segment_length,a,b,c,disc,q,t1,t2,magnitude,magnitude2,sign,sign1,sign2;
    s32 hit;
    if(!D_0051CD28[0]) return 0;
    {
        f32 *out=direction;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(end)
            lqc2 vf2,0(start)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(out)
        }
    }
    segment_length=length_xyz(direction);
    normalize_vector3_in_place(direction);
    {
        f32 *out=delta;
        const f32 *center=sphere->center;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(start)
            lqc2 vf2,0(center)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(out)
        }
    }
    a=direction[2]+(direction[0]+direction[1]);
    b=2.0f*dot_product_xyz(direction,delta);
    c=squared_length_xyz(delta)-sphere->radius_term;
    disc=b*b-4.0f*a*c;
    if(disc<0.0f) return 0;
    if(b<0.0f) sign=-1.0f; else sign=1.0f;
    q=-(b+sign*sqrtf(disc))/2.0f;
    t1=q/a;
    t2=c/q;
    magnitude=__s_abs(t1);
    magnitude2=__s_abs(t2);
    if(!(magnitude<=magnitude2)) {
        f32 temp=t1;
        magnitude=magnitude2;
        t1=t2;
        t2=temp;
    }
    hit=0;
    if(t2<0.0f) sign2=-1.0f; else sign2=1.0f;
    if(t1<0.0f) sign1=-1.0f; else sign1=1.0f;
    if(sign1==sign2) {
        if(magnitude<=segment_length) hit=1;
    } else {
        hit=1;
        if(!(t1<0.0f)) t1=t2;
    }
    if(hit) {
        scale_vector4(t1,point,direction);
        {
            const f32 *center=sphere->center;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1,0(point)
                lqc2 vf2,0(start)
                vadd.xyz vf1,vf1,vf2
                sqc2 vf1,0(point)
                lqc2 vf1,0(point)
                lqc2 vf2,0(center)
                vsub.xyz vf1,vf1,vf2
                sqc2 vf1,0(normal)
            }
        }
        normalize_vector3_in_place(normal);
        return 1;
    }
    return 0;
}
