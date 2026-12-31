#include "m2c_prelude.h"
typedef union { u128 alignment; f32 xyzw[4]; } TaskVec;
typedef struct {
    TaskVec eye,aim;
    s32 enabled,motion_kind,variant;
    u32 field2c;
    s32 selector_flags;
    u32 clip_file_word;
    s32 clip_index;
    f32 start_frame,frame_count,blend;
    u32 field48;
    f32 yaw;
} TaskMotionRecord;
extern void *memset_001258f8(void *,s32,u32);
extern void FUN_001a8770(s32,TaskMotionRecord *);
extern s32 FUN_001ac110(void);
extern void dispatch_character_operation_callback(s32,void *);
extern u32 get_character_slot_word_0x270c(s32);
extern void (*D_004682EC[])(void);
extern u8 *D_00470570;
void FUN_001ae980(void)
{
    void (*callback)(void);
    u8 *initial=D_00470570;
    f32 transition_start;
    f32 interval=180.0f;
    s32 now=(s32)(*(f32 *)(initial+0x890c)/interval);
    s32 prev=(s32)(*(f32 *)(initial+0x8910)/interval);
    if(now!=prev) {
        u8 *actor=((u8 **)(initial+0x8934))[now];
        dispatch_character_operation_callback(1,actor);
        if(*(s16 *)(actor+0x1abc)>=0) {
            TaskMotionRecord record;
            memset_001258f8(&record,0,0x50);
            record.clip_file_word=get_character_slot_word_0x270c(*(s32 *)(actor+0x1350));
            record.clip_index=*(s16 *)(actor+0x1abc);
            record.enabled=1;record.motion_kind=7;
            record.selector_flags=8;
            record.blend=0.5f;
            record.start_frame=0.0f;
            record.yaw=360.0f*((f32)*(s32 *)(actor+0x17a4)/65536.0f);
            {
                TaskVec *dest=&record.aim;
                TaskVec *src=(TaskVec *)(actor+0x40);
                /* VU0 macro code */
                asm volatile { lqc2 vf1,0(src)
                               sqc2 vf1,0(dest) }
            }
            FUN_001a8770(1,&record);
        } else {
            TaskMotionRecord record;
            memset_001258f8(&record,0,0x50);
            record.motion_kind=0;
            record.enabled=1;
            record.variant=*(s32 *)(actor+0x1350);
            FUN_001a8770(1,&record);
        }
    }
    *(f32 *)(D_00470570+0x8910)=*(f32 *)(D_00470570+0x890c);
    *(f32 *)(D_00470570+0x890c)+=*(f32 *)(D_00470570+0x88f0);
    if(!(*(f32 *)(D_00470570+0x890c)<=100000000.0f)) {
        *(f32 *)(D_00470570+0x8910)=0.0f;
        *(f32 *)(D_00470570+0x890c)=*(f32 *)(D_00470570+0x88f0);
    }
    if(FUN_001ac110()!=0 || !(*(f32 *)(initial+0x890c)<180.0f*(f32)*(s32 *)(initial+0x88d8))) {
        u8 *current;
        callback = D_004682EC[0];
        callback();
        {f32 step=0.025f; transition_start=1.0f;
         current=D_00470570;
         *(f32 *)(current+0x8920)=transition_start; *(f32 *)(current+0x8924)=step;}
    }
}
