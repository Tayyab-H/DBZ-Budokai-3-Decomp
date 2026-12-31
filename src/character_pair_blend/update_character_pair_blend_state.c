#include "m2c_prelude.h"
typedef struct { u8 *p; u32 n; } Arg;
typedef union { u128 q; f32 lanes[4]; } Vec;
extern u8 *D_00470570;
extern void FUN_002470b0(s32,Arg);
extern void FUN_00247080(s32);
extern void FUN_00247060(void *,f32);
extern void FUN_00226030(s32,const void *);
extern void FUN_001e9b00(s32,s32,s32,s32,f32,f32);
extern void begin_character_audio_resource_transition(void *,s32,s32,s32);
extern void set_character_audio_resource_gain(f32,void *);
static inline void interpolate(void *out,const void *left,f32 fraction,const void *right)
{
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
        sqc2 vf1, 0(out)
    }
}
s32 update_character_pair_blend_state(const Vec *first,const Vec *second)
{
    u8 *scene=D_00470570;
    s32 mode=*(s8 *)(scene+0x8ab9);
    Vec midpoint;
    s32 event[4];
    Arg arg;
    if(mode==0) return 0;
    switch((s8)mode) {
    case 1:
        *(s16 *)(*(u8 **)(scene+0x8934)+0xcb4)=2;
        *(s16 *)(*(u8 **)(scene+0x8938)+0xcb4)=2;
        arg.n=3;
        arg.p=*(u8 **)(scene+0x8934);
        FUN_002470b0(-1,arg);
        arg.p=*(u8 **)(scene+0x8938);
        FUN_002470b0(-1,arg);
        interpolate(&midpoint,first,0.5f,second);
        FUN_00247080((s32)&midpoint);
        event[0]=-1;
        FUN_00226030(0x2f,event);
        *(s16 *)(*(u8 **)(scene+0x8934)+0x1a36)=0;
        *(s16 *)(*(u8 **)(scene+0x8934)+0x1a38)=0;
        *(s16 *)(*(u8 **)(scene+0x8934)+0x1a34)=0;
        *(s16 *)(*(u8 **)(scene+0x8938)+0x1a36)=0;
        *(s16 *)(*(u8 **)(scene+0x8938)+0x1a38)=0;
        *(s16 *)(*(u8 **)(scene+0x8938)+0x1a34)=0;
        FUN_001e9b00(1,0x24,0,0,0.0f,1.0f);
        begin_character_audio_resource_transition(scene+(*(s32 *)(*(u8 **)(scene+0x8934)+0x1350)+3)*0x20+0x5c4,0x6a,0,-1);
        *(s8 *)(scene+0x8ab9)=2;
    case 2:
        {
            s32 difference=*(s16 *)(*(u8 **)(scene+0x8934)+0x1a38)-*(s16 *)(*(u8 **)(scene+0x8938)+0x1a38);
            f32 blend,delta,gain;
            difference = difference > 100 ? 100 : difference < -100 ? -100 : difference;
            blend=(f32)(difference+100)/200.0f;
            FUN_00247060(*(u8 **)(scene+0x8934),blend);
            FUN_00247060(*(u8 **)(scene+0x8938),1.0f-blend);
            delta=blend-0.5f;
            delta = delta < 0.0f ? -delta : delta;
            gain=0.2f+2.0f*delta;
            gain = gain < 1.0f ? gain : 1.0f;
            gain = 0.7f+0.3f*gain;
            set_character_audio_resource_gain(gain,scene+(*(s32 *)(*(u8 **)(scene+0x8934)+0x1350)+3)*0x20+0x5c4);
        }
        break;
    }
    return 1;
}
