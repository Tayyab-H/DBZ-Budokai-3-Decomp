#include "m2c_prelude.h"
typedef union {u128 alignment; f32 f[4];} Vec;
typedef struct {Vec position,direction;u8 pad20[0x28];s16 kind;} Input;
typedef struct {u8 pad00[0x38];s32 status;} Resource;
typedef struct {Vec position,direction,previous;void *actor;Input *input;u8 pad38[8];Resource *resource;u8 pad44[12];s16 flags;} State;
typedef struct {Vec *position,*direction;void *actor;u8 opaque0C[8];s16 selector14,selector16;u8 opaque18[8];} __attribute__((aligned(16))) Request;
extern void (*D_0046A3FC[4])(Request *);
extern void normalize_vector3_in_place(f32 *);
extern void build_half_angle_quaternion(void *,void *,void *);
extern void FUN_00209950(Resource *,const Vec *,s32);
extern void FUN_00208f70(Resource *);
s32 FUN_0021a620(State *state) {
    Request request; Vec quaternion,axis,middle; 
    void *actor=state->actor;
    Input *input=state->input;
    Request copy;
    {Vec *out=&state->position;Vec *in=&input->position;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(in)
                   sqc2 vf1,0(out)}
    }
    {Vec *out=&state->direction; Vec *in=&input->direction;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(in)
                   sqc2 vf1,0(out)}
    }
    if((s64)(s16)state->flags&1) return 1;
    if(input->kind==0) {
        Vec *dir;
        request.position=&state->position;
        request.direction=&state->direction;
        dir=request.direction;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1,0(dir)
            vsub.xyz vf1,vf0,vf1
            sqc2 vf1,0(dir)
        }
        request.actor=actor;
        copy=request;
        D_0046A3FC[0](&copy);
        state->flags|=1;
    }
    if(state->resource!=0) {
        {Vec *out=&middle; Vec *a=&state->direction; Vec *b; f32 half;s32 bits;
        axis.f[0]=0.0f;axis.f[2]=0.0f;axis.f[1]=1.0f;axis.f[3]=1.0f;
        b = &state->previous;
        half=0.5f;
         /* VU0 macro code */
         asm volatile {
            lqc2 vf1,0(a)
            lqc2 vf2,0(b)
            mfc1 bits,half
            qmtc2 bits,vf3
            vsub.xyz vf2,vf2,vf1
            vaddax.xyz acc,vf1,vf0x
            vmaddx.xyz vf1,vf2,vf3x
            sqc2 vf1,0(out)
         }
        }
        normalize_vector3_in_place(middle.f);
        {Vec *out=&middle;
         /* VU0 macro code */
         asm volatile {
            lqc2 vf1,0(out)
            vsub.xyz vf1,vf0,vf1
            sqc2 vf1,0(out)
         }
        }
        build_half_angle_quaternion(&quaternion,&axis,&middle);
        FUN_00209950(state->resource,&quaternion,0);
    }
    {Vec *out=&state->previous; Vec *in=&state->direction;
     /* VU0 macro code */
     asm volatile {lqc2 vf1,0(in)
                   sqc2 vf1,0(out)}
    }
    if(state->resource!=0) {
        FUN_00208f70(state->resource);
        if(state->resource->status<0)state->resource=0;
    }
    return 0;
}



