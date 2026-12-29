#include "m2c_prelude.h"
typedef union {u128 align; f32 f[4];} Vector;
typedef struct {u8 pad[12];f32 time;} Timer;
typedef struct {void *position;void *direction;u8 pad08[0x18];s16 type,slot;u8 pad24[8];} ShotRequest;
extern u8 *D_00470570,*D_0046FDD0;
extern s8 D_004703F4;
extern void (*D_00469CC4[])(ShotRequest *);
extern void *memset_001258f8(void *,s32,u32);
extern void FUN_0020d780(void *);
extern void retire_tcb_record(void *);
void FUN_00216880(u8 *task) {
    Timer *timer=(Timer *)(task+0x30);
    s32 paused;
    u8 *scene_block;
    if(D_00470570) paused=*(s32 *)(D_00470570+0x88ec);
    else paused=0;
    if(paused==0) {
        if(timer->time<700.0f) {
            f32 step;
            if(D_00470570) step=*(f32 *)(D_00470570+0x88f0);
            else if(D_004703F4!=3) step=1.0f;
            else step=1.2f;
            timer->time+=step;
        } else {
            retire_tcb_record(task);
            *(s32 *)(D_0046FDD0+0x1a8)=0;
            return;
        }
        {
            f32 step;
            if(!(timer->time<*(f32 *)(D_0046FDD0+0x1ac))) {
                Vector position,direction;
                ShotRequest request;
                {
                    Vector *out;
                    u8 *first;
                    u8 *scene;
                    u8 *peer;
                    f32 half;
                    u32 bits;
                    scene=D_00470570;
                    scene_block = scene + 0x830;
                    half=0.5f;
                    out=&position;
                    peer=*(u8 **)(scene+0x1b84);
                    first=scene+0x830;
                    first+=0x650;
                    peer+=0x650;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1,0(first)
                        lqc2 vf2,0(peer)
                        mfc1 bits,half
                        qmtc2 bits,vf3
                        vsub.xyz vf2,vf2,vf1
                        vaddax.xyz acc,vf1,vf0x
                        vmaddx.xyz vf1,vf2,vf3x
                        sqc2 vf1,0(out)
                    }
                }
                memset_001258f8(&request,0,0x2c);
                FUN_0020d780(&direction);
                request.position=&position;
                request.direction=&direction;
                request.type=0x12;
                request.slot=0;
                D_00469CC4[0](&request);
                if(D_00470570) step=*(f32 *)(D_00470570+0x88f0);
                else if(D_004703F4!=3) step=1.0f;
                else step=1.2f;
                *(f32 *)(D_0046FDD0+0x1ac)+=15.0f*step;
            }
        }
    }
}

