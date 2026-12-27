#include "m2c_prelude.h"
typedef union PairVector {u128 align; f32 v[4];} PairVector;
typedef struct PairFrame {PairVector b_local,b_delta,a_local,a_delta,a_point,b_point;} PairFrame;
extern f32 dot_product_xyz(const f32 *,const f32 *);
extern f32 normalize_vector3_in_place(f32 *);
extern void scale_vector4(f32,f32 *,const f32 *);
static inline void copy_vector(PairVector *dest,const void *source){
  /* VU0 macro code */
  asm volatile { lqc2 vf1,0(source)
        sqc2 vf1,0(dest) }
}
static inline void subtract_vector(void *dest,const void *a,const void *b){
  /* VU0 macro code */
  asm volatile { lqc2 vf1,0(a)
        lqc2 vf2,0(b)
        vsub.xyz vf1,vf1,vf2
        sqc2 vf1,0(dest) }
}
void FUN_001c37f0(u8 *actor,f32 *result){
    PairVector b_point,a_point,a_delta,a_local,b_delta,b_local;
    u8 *partner=*(u8 **)(actor+0x1354);
    s16 mode=*(s16 *)(actor+0xCAC), other;
    f32 projection;
    switch(mode){
    case 0:case 1:case 2:case 3:case 4:case 9:case 11:case 18:
        copy_vector(&a_point,actor+0x40);
        a_point.v[1]=*(f32 *)(actor+0x64);
        break;
    case 25:case 26:
        {void *dest=&a_delta; const void *a=partner+0x50; const void *b=actor+0x50;
        /* VU0 macro code */
        asm volatile { lqc2 vf1,0(a)
            lqc2 vf2,0(b)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest) }
        }
        a_delta.v[1]=0;
        {void *dest=&a_local; const void *a=actor+0x90; const void *b=actor+0x50;
        /* VU0 macro code */
        asm volatile { lqc2 vf1,0(a)
            lqc2 vf2,0(b)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest) }
        }
        a_local.v[1]=0;
        normalize_vector3_in_place(a_delta.v);
        projection=dot_product_xyz(a_delta.v,a_local.v);
        scale_vector4(projection,a_point.v,a_delta.v);
        {PairVector *dest=&a_point; const void *source=actor+0x50;
        /* VU0 macro code */
        asm volatile { lqc2 vf1,0(dest)
            lqc2 vf2,0(source)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest) }
        }
        a_point.v[1]=*(f32 *)(actor+0x94);
        break;
    default:
        copy_vector(&a_point,actor+0x60);
        break;
    }
    if(*(s16 *)(actor+0x181C)!=0) a_point.v[1]=*(f32 *)(actor+0x1818);
    other=*(s16 *)(partner+0xCAC);
    switch(other){
    case 0:case 1:case 2:case 3:case 4:case 9:case 11:case 18:
        copy_vector(&b_point,partner+0x40);
        b_point.v[1]=*(f32 *)(partner+0x64);
        break;
    case 5: case 6:
        subtract_vector(&b_delta,actor+0x50,partner+0x50);
        b_delta.v[1]=0;
        {void *dest=&b_local; const void *a=partner+0x90; const void *b=partner+0x50;
        /* VU0 macro code */
        asm volatile { lqc2 vf1,0(a)
            lqc2 vf2,0(b)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest) }
        }
        b_local.v[1]=0;
        normalize_vector3_in_place(b_delta.v);
        projection=dot_product_xyz(b_delta.v,b_local.v);
        scale_vector4(projection,b_point.v,b_delta.v);
        {PairVector *dest=&b_point; const void *source=partner+0x50;
        /* VU0 macro code */
        asm volatile { lqc2 vf1,0(dest)
            lqc2 vf2,0(source)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest) }
        }
        b_point.v[1]=*(f32 *)(partner+0x94);
        break;
    default:
        copy_vector(&b_point,partner+0x60);
        break;
    }
    if(*(s16 *)(partner+0x181C)!=0) b_point.v[1]=*(f32 *)(partner+0x1818);
    {const void *a=&b_point; const void *b=&a_point; void *dest=result;
        /* VU0 macro code */
        asm volatile { lqc2 vf1,0(a)
            lqc2 vf2,0(b)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dest) }
        }
}

