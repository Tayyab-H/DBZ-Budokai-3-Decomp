#include "m2c_prelude.h"
#include "collision_segment_geometry.h"
#include "vector_math.h"
typedef union {u128 q;f32 f[4];} Vector;
extern s32 D_0051CD28[];
f32 collision_point_segment_distance(const f32 point[4],const f32 segment_start[4],const f32 segment_end[4]) {
    Vector p,a,b,ab,ap,projected;
    f32 scalar,dist;
    s32 inbounds;
    if(D_0051CD28[0]==0) return 0.0f;
    {
        Vector *out=&p;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(point)
                      sqc2 vf1,0(out)}
    }
    p.f[1]=0.0f;
    {
        Vector *out=&a;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(segment_start)
                      sqc2 vf1,0(out)}
    }
    a.f[1]=0.0f;
    {
        Vector *out=&b;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(segment_end)
                      sqc2 vf1,0(out)}
    }
    {
        Vector *out=&ab;
        Vector *first=&b;
        Vector *second=&a;
        b.f[1]=0.0f;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(first)
                      lqc2 vf2,0(second)
                      vsub.xyz vf1,vf1,vf2
                      sqc2 vf1,0(out)}
    }
    {
        Vector *out=&ap;
        Vector *first=&p;
        Vector *second=&a;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(first)
                      lqc2 vf2,0(second)
                      vsub.xyz vf1,vf1,vf2
                      sqc2 vf1,0(out)}
    }
    scalar=dot_product_xyz(ap.f,ab.f);
    dist=distance_between_xyz_points(a.f,b.f);
    scale_vector4(scalar/dist,projected.f,ab.f);
    {
        Vector *out=&projected; Vector *second=&a;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(out)
                      lqc2 vf2,0(second)
                      vadd.xyz vf1,vf1,vf2
                      sqc2 vf1,0(out)}
    }
    inbounds=0;
    if(a.f[0]<b.f[0]) {
        if(!(projected.f[0]<a.f[0]) && projected.f[0]<=b.f[0]) ++inbounds;
    } else {
        if(projected.f[0]<=a.f[0] && !(projected.f[0]<b.f[0])) ++inbounds;
    }
    if(a.f[2]<b.f[2]) {
        if(!(projected.f[2]<a.f[2]) && projected.f[2]<=b.f[2]) ++inbounds;
    } else {
        if(projected.f[2]<=a.f[2] && !(projected.f[2]<b.f[2])) ++inbounds;
    }
    if(inbounds<2) {
        scalar=distance_between_xyz_points(p.f,a.f);
        dist=distance_between_xyz_points(p.f,b.f);
        if(scalar<dist) return scalar;
        return dist;
    } else {
        Vector *out=&projected; Vector *second=&p;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(out)
                      lqc2 vf2,0(second)
                      vsub.xyz vf1,vf1,vf2
                      sqc2 vf1,0(out)}
        return length_xyz(projected.f);
    }
}


