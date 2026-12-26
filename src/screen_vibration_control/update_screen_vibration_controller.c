#include "m2c_prelude.h"
typedef struct { s32 controller,slot; u8 start,target,flags,random; f32 elapsed,duration; } Local;
typedef struct { u16 type; u8 level,secondary; } Command;
extern u8 *D_00470570;
extern void retire_tcb_record(void *);
extern void FUN_001a3610(s32);
extern u32 advance_pseudorandom_state(s32);
extern void memset_001258f8(void *,s32,s32);
extern void allocate_animation_event_subscription(u8 *,s32,s32,s32);
void update_screen_vibration_controller(void *task)
{
    u8 *scene=D_00470570;
    Local *local=(Local *)((u8 *)task+0x30);
    s32 level;
    f32 fraction;
    u8 levels[8];
    Command command;
    if(!scene || !(local->elapsed<=local->duration)) { retire_tcb_record(task); return; }
    if(scene?*(s32 *)(scene+0x88ec):0) { FUN_001a3610(local->slot); return; }
    fraction=local->elapsed/local->duration;
    level=(s32)((f32)(u32)local->start*(1.0f-fraction)+(f32)(u32)local->target*fraction);
    if(local->flags&4) {
        u32 random=advance_pseudorandom_state(0x20);
        s32 strength=local->random;
        s32 random_delta=(s32)(random%200u)-100;
        level+=strength*random_delta/100;
    }
    if(level>255) level=255;
    if(level<0) level=0;
    level=(u8)level;
    memset_001258f8(levels,0,8);
    if((local->flags&2 || (level&255)>=128) && !(local->flags&1)) levels[1]=((level&255)-128)|1;
    levels[0]=level;
    command.type=0x1000;
    command.level=levels[0];
    command.secondary=levels[1];
    allocate_animation_event_subscription((u8 *)&command,local->slot,0x20,0x40000000);
    local->elapsed+=*(f32 *)(D_00470570+0x88f0);
    if(*(s16 *)(D_00470570+0x8944)==0 && !(local->duration-local->elapsed<100.0f)) {
        local->start=level;
        local->target=0;
        local->duration=100.0f;
        local->elapsed=0.0f;
        local->flags&=~2;
        local->flags|=1;
    }
    if(!(local->elapsed<500.0f) && !(local->duration<600.0f)) {
        local->start=level;
        local->target=0;
        local->duration=100.0f;
        local->elapsed=0.0f;
        local->flags&=~2;
        local->flags|=1;
    }
}
