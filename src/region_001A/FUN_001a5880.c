#include "m2c_prelude.h"
typedef union CameraVector { u128 alignment; f32 value[4]; } CameraVector;
extern s32 push_vu_register_state(const void *);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern const u8 D_003F0800[];
extern u8 *D_00470570;
#define I(p,o) (*(s32 *)((p)+(o)))
#define F(p,o) (*(f32 *)((p)+(o)))
static inline u8 *fighter(u8 *scene,s32 side)
{
    u32 offset=(u32)side*4u;
    return ((u8 **)((u32)offset+(u32)scene))[0x8934/4];
}
void FUN_001a5880(void)
{
    struct {
        CameraVector next_origin;
        CameraVector next_target;
        CameraVector target_rotated;
        CameraVector origin_rotated;
    } vectors;
    f32 angle;
    u8 *scene=D_00470570;
    u8 *root=scene+0xA0;
    u8 *current=root+0xB0;
    u8 *target=root+0x160;
    f32 blend;
    u8 *p0;
    u8 *p1;
    u8 *dst;
    u32 bits;
    u8 *next_target;
    angle=0.7853982f;
    if(angle<0.08726647f) angle=0.08726647f;
    if(!(angle<=3.0543263f)) angle=3.0543263f;
    F(current,0x34)=angle;
    if(F(root,0x13C)==0.0f) {
        s32 side=I(target,0x28);
        switch(side) {
        case 0:
        case 1:
            push_vu_register_state(D_003F0800);
            rotate_loaded_vu_matrix_pair_about_y(I(fighter(scene,I(target,0x28)),0x17A4));
            {
            u8 *dst=(u8 *)&vectors.target_rotated;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(target)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(dst)
            }
            }
            pop_vu_register_states(1);
            {
            const u8 *p0=(u8 *)&vectors.target_rotated;
            const u8 *p1=fighter(scene,I(target,0x28))+0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(p0)
                lqc2 vf2, 0(p1)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(target)
            }
            }
            break;
        }
        side=I(target,0x2C);
        switch(side) {
        case 0:
        case 1:
            push_vu_register_state(D_003F0800);
            rotate_loaded_vu_matrix_pair_about_y(I(fighter(scene,I(target,0x2C)),0x17A4));
            {
            u8 *dst;
            const u8 *p0=target+0x10;
            dst=(u8 *)&vectors.origin_rotated;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(p0)
                vmulax.xyzw acc, vf28, vf1x
                vmadday.xyzw acc, vf29, vf1y
                vmaddz.xyz vf1, vf30, vf1z
                sqc2 vf1, 0(dst)
            }
            }
            pop_vu_register_states(1);
            {
            u8 *dst;
            const u8 *p0=(u8 *)&vectors.origin_rotated;
            const u8 *p1=fighter(scene,I(target,0x2C))+0x650;
            dst=target+0x10;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(p0)
                lqc2 vf2, 0(p1)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(dst)
            }
            }
            break;
        }
    }
    blend=F(target,0x48)*F(scene,0x88F0);
    blend=blend<1.0f?blend:1.0f;
    p1=target+0x10;
    dst=(u8 *)&vectors.next_target;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(current)
        lqc2 vf2, 0(p1)
        mfc1 bits, blend
        nop
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz acc, vf1, vf0
        vmaddx.xyz vf1, vf2, vf3
        sqc2 vf1, 0(dst)
    }
    p0=current+0x10;
    dst=(u8 *)&vectors.next_origin;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(p0)
        lqc2 vf2, 0(target)
        mfc1 bits, blend
        nop
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz acc, vf1, vf0
        vmaddx.xyz vf1, vf2, vf3
        sqc2 vf1, 0(dst)
    }
    p0=(u8 *)&vectors.next_origin;
    dst=current+0x10;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(p0)
        sqc2 vf1, 0(dst)
    }
    next_target=(u8 *)&vectors.next_target;
    I(current,0x38)|=1;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(next_target)
        sqc2 vf1, 0(current)
    }
    I(current,0x38)|=1;
}
