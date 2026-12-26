#include "m2c_prelude.h"
typedef union { u128 align; f32 lane[4]; } Vector;
void save_vu_matrix_and_load_optional(const void *);
void write_motion_matrix_from_quaternion(f32 *,const void *,const void *);
void scale_vector4(f32,f32 *,const f32 *);
extern s32 D_003F0800[];
extern f32 D_0051D9AC[];
void FUN_00202b50(u8 *actor,u8 *input,u8 *target) {
    Vector origin,delta,axis,cross;
    {
        f32 *dst=origin.lane; u8 *src=input+0x30;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            sqc2 vf1, 0(dst)
        }
    }
    {
        f32 *dst=axis.lane; u8 *src=input+0x40;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(src)
            sqc2 vf1, 0(dst)
        }
    }
    if(*(u32 *)(input+8)&1) {
        f32 *dst=origin.lane;
        u8 *src=actor+0x10;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(dst)
            lqc2 vf2, 0(src)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    if(*(u32 *)(input+8)&2) {
        save_vu_matrix_and_load_optional(D_003F0800);
        write_motion_matrix_from_quaternion(0,actor+0x20,0);
        {
            f32 *dst=axis.lane; f32 *src=axis.lane;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                vmulax.xyzw ACC, vf28, vf1x
                vmadday.xyzw ACC, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(dst)
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }
    }
    {
        f32 *dst;
        u8 *point;
        f32 *src;
        point=target+0x10;
        src=origin.lane;
        dst=delta.lane;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(point)
            lqc2 vf2, 0(src)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    {
        f32 *dst;
        f32 *first;
        f32 *second;
        first=axis.lane;
        second=delta.lane;
        dst=cross.lane;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(first)
            lqc2 vf2, 0(second)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf1, vf2, vf1
            sqc2 vf1, 0(dst)
        }
    }
    scale_vector4(*D_0051D9AC,delta.lane,cross.lane);
    {
        u8 *dst=target+0x20;
        f32 *src=delta.lane;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(dst)
            lqc2 vf2, 0(src)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    {
        f32 *dst=cross.lane;
        f32 *first=axis.lane;
        f32 *second=cross.lane;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(first)
            lqc2 vf2, 0(second)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf1, vf2, vf1
            sqc2 vf1, 0(dst)
        }
    }
    scale_vector4(*D_0051D9AC,delta.lane,cross.lane);
    {
        u8 *dst=target+0x20;
        f32 *src=delta.lane;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(dst)
            lqc2 vf2, 0(src)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
}


