#include "m2c_prelude.h"
#include "vector_math.h"
typedef union { f32 v[4]; u128 aligned; } Vec;
typedef struct {
    Vec origin;
    Vec look_at;
    u8 pad20[0x14];
    f32 fov;
    u32 flags;
} Camera;
typedef struct {
    u8 pad00[0xb0];
    Camera camera;
    u8 padF0[0x4c];
    f32 tick;
} CameraState;
extern Vec D_00427430[];
extern u8 *D_00470570;
extern f32 sinf_0011f4c0(f32);
extern f32 cosf_0011f220(f32);
void FUN_001a6740(void)
{
    f32 lateral;
    Vec target;
    CameraState *state;
    Vec focus;
    Vec axis;
    Vec delta;
    Vec cross;
    Camera *camera;
    s32 side;
    u8 *actor;
    f32 rate;
    u8 *scene;
    f32 angle;
    f32 forward;
    f32 sign;
    f32 fov;
    scene=D_00470570;
    side=*(s32 *)(scene+0x228);
    state=(CameraState *)(scene+0xa0);
    /* retail tests side here with identical arms (an empty branch remains) */
    { Camera *view=&state->camera; camera = side!=0 ? view : view; }
    {
        u32 offset=(u32)side*0x2020u;
        actor=(u8 *)((u32)scene+offset)+0x830;
    }
    rate=3.1f;
    {
        f32 fraction = state->tick / (60.0f * rate);
        f32 *dst=target.v;
        const f32 *left=(f32 *)(actor+0x680);
        const f32 *right=(f32 *)(actor+0x650);
        u32 bits;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left)
            lqc2 vf2, 0(right)
            mfc1 bits, fraction
            qmtc2 bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz acc, vf1, vf0x
            vmaddx.xyz vf1, vf2, vf3x
            sqc2 vf1, 0(dst)
        }
    }
    {
        f32 *dst = focus.v;
        f32 *src=target.v;
        /* VU0 macro code */
        asm volatile { lqc2 vf1, 0(src)
 sqc2 vf1, 0(dst) }
    }
    focus.v[1]-=2.0f;
    if(state->tick!=0.0f) {
        {
        f32 *dst=focus.v;
        const f32 *left=camera->look_at.v;
        const f32 *right=focus.v;
        f32 fraction=0.015f;
        u32 bits;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left)
            lqc2 vf2, 0(right)
            mfc1 bits, fraction
            qmtc2 bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz acc, vf1, vf0x
            vmaddx.xyz vf1, vf2, vf3x
            sqc2 vf1, 0(dst)
        }
    }
    }
    {
        f32 *dst=camera->look_at.v;
        f32 *src=focus.v;
        /* VU0 macro code */
        asm volatile { lqc2 vf1, 0(src)
 sqc2 vf1, 0(dst) }
    }
    camera->flags|=1;
    axis=D_00427430[0];
    {
        f32 *dst=delta.v;
        const f32 *left=(f32 *)(actor+0x40);
        const f32 *right=(f32 *)(*(u8 **)(actor+0x1354)+0x40);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left)
            lqc2 vf2, 0(right)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    {
        f32 *dst=cross.v;
        f32 *left=axis.v;
        f32 *right=delta.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left)
            lqc2 vf2, 0(right)
            vopmula.xyz acc, vf1, vf2
            vopmsub.xyz vf1, vf2, vf1
            sqc2 vf1, 0(dst)
        }
    }
    angle=1.8849558f*(state->tick/(20.0f+60.0f*rate));
    forward=-20.0f*sinf_0011f4c0(angle);
    if(side==1) sign=-1.0f; else sign=1.0f;
    lateral=sign*(20.0f*cosf_0011f220(angle));
    scale_normalize_xyz_copy_and_return_length(forward,delta.v,delta.v);
    scale_normalize_xyz_copy_and_return_length(lateral,cross.v,cross.v);
    {
        f32 *left=delta.v;
        f32 *right=cross.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left)
            lqc2 vf2, 0(right)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(left)
        }
    }
    {
        f32 *left=delta.v;
        const f32 *right=(f32 *)(actor+0x40);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(left)
            lqc2 vf2, 0(right)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(left)
        }
    }
    delta.v[1]+=4.0f;
    delta.v[1]+=10.0f*(state->tick/(60.0f*rate));
    {
        f32 *dst=camera->origin.v;
        f32 *src=delta.v;
        /* VU0 macro code */
        asm volatile { lqc2 vf1, 0(src)
 sqc2 vf1, 0(dst) }
    }
    camera->flags|=1;
    { f32 span=35.0f*(state->tick/(60.0f*rate));
    f32 degrees=35.0f+span;
    fov=(3.1415927f*(2.0f*degrees))/360.0f; }
    if(fov<0.08726647f) fov=0.08726647f;
    if(!(fov<=3.0543263f)) fov=3.0543263f;
    camera->fov=fov;
}

