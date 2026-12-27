#include "common.h"
typedef union {u128 alignment; f32 xyzw[4];} TaskVec;
typedef struct {u8 pad00[0x40];TaskVec position;u8 pad50[0x1300];s32 index;u8 pad1354[0x450];s32 angle;u8 pad17a8[0x314];s16 clip_index;} Actor;
typedef struct {u8 pad00[0x7E6];s16 mode;u8 pad7e8[0x80F0];s32 count;u8 pad88dc[0x1C];s32 stage;u8 pad88fc[0x10];s32 stage_counter,stage_counter_2;u8 pad8914[0x20];Actor *motion_actor;u8 pad8938[0x176];s8 fade_flag;} Context;
typedef struct {TaskVec eye,aim;s32 enabled,motion_kind,variant;u32 field2c;s32 selector_flags;u32 clip_file_word;s32 clip_index;f32 start_frame,frame_count,blend;u32 field48;f32 yaw;} TaskMotionRecord;
typedef struct {s32 mask; s32 pad; s16 values[4];} Packet;
extern Context *D_00470570;
extern void dispatch_character_operation_callback(s32,void *);
extern void FUN_001a8770(s32,TaskMotionRecord *);
extern void FUN_00226030(s32,void *);
extern void dispatch_character_audio_fade_mode(s32);
extern u32 get_character_slot_word_0x270c(s32);
extern void *memset_001258f8(void *,s32,u32);
void FUN_001aebf0(void)
{
    Packet packet;
    s32 event_control[4];
    TaskMotionRecord motion,default_motion;
    Context *state=D_00470570;
    s32 i;
    Actor *actor;
    state->stage=2;
    state->stage_counter=0;
    state->stage_counter_2=0;
    state->fade_flag=0;
    packet.mask=0;
    for(i=0;i<state->count;i++) {
        packet.mask|=1<<i;
        packet.values[i]=0;
    }
    dispatch_character_operation_callback(0,&packet);
    dispatch_character_operation_callback(1,0);
    dispatch_character_operation_callback(1,state->motion_actor);
    actor=state->motion_actor;
    if(actor->clip_index>=0) {
        memset_001258f8(&motion,0,sizeof(motion));
        motion.clip_file_word=get_character_slot_word_0x270c(actor->index);
        motion.clip_index=actor->clip_index;
        motion.enabled=1;
        motion.motion_kind=7;
        motion.selector_flags=8;
        motion.blend=0.5f;
        motion.start_frame=0.0f;
        motion.yaw=360.0f*((f32)actor->angle/65536.0f);
        {
            TaskVec *to=&motion.aim;
            const TaskVec *from=&actor->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(from)
                sqc2 vf1, 0(to)
            }
        }
        FUN_001a8770(1,&motion);
    } else {
        memset_001258f8(&default_motion,0,sizeof(default_motion));
        default_motion.motion_kind=0;
        default_motion.enabled=1;
        default_motion.variant=actor->index;
        FUN_001a8770(1,&default_motion);
    }
    event_control[0]=0;
    FUN_00226030(0x27,event_control);
    dispatch_character_audio_fade_mode(state->mode);
}
