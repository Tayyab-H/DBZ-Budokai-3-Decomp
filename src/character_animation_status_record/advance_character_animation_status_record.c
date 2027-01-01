#include "m2c_prelude.h"
typedef struct AnimationStatusEvent {u8 pad[4];s16 first,last;u32 bits;u16 flags;} AnimationStatusEvent;
typedef struct AnimationStatusSlot {u32 bits;u8 pad4[8];AnimationStatusEvent *event;} AnimationStatusSlot;
typedef struct AnimationStatusQueue {u8 pad[0x1F8];AnimationStatusSlot slots[32];s32 producer,consumer;} AnimationStatusQueue;
typedef struct AnimationActor {
    u8 pad0[0xC58]; f32 frame;
    u8 padC5C[0xCA4-0xC5C]; f32 blend_start,blend_speed;
    u8 padCAC[8]; s16 phase,secondary_phase;
    u8 padCB8[0x1354-0xCB8]; u8 *peer;
    u8 pad1358[8]; AnimationStatusQueue queue;
    u8 pad1760[0x40]; AnimationStatusEvent *active_event;
    u8 pad17A4[0x1864-0x17A4]; s32 transform_pending;
    u8 pad1868[0x1FFB-0x1868]; s8 state1, pad1FFC, state2;
    u8 pad1FFE[6]; s8 entered, pad2005, control;
    u8 pad2007[8]; s8 blocked;
    u8 pad2010[3]; s8 inhibited;
} AnimationActor;
typedef struct ActionRequest {u8 *actor;u8 *peer;} ActionRequest;
extern void update_character_animation_transition_status(u8 *);
extern void FUN_001abd30(void *);
extern void set_character_animation_transform(u8 *);
extern void dispatch_character_action_callback(s32,void *);
extern void start_character_timed_flag_state(u8 *);
extern void record_character_animation_status_event(s32,void *);
extern void (*D_0046849C[])(u8 *);
extern void (*D_00468518[])(u8 *);
extern void (*D_00468528[])(u8 *);
extern u8 *D_00470570;
#define F(p,t,o) (*(t *)((u8 *)(p)+(o)))
static inline s32 animation_paused(void)
{
    if(D_00470570) return F(D_00470570,u32,0x8AA8)&1;
    return 0;
}
static inline s32 last_animation_frame(s32 first,s32 last)
{
    s32 minimum=first+1;
    return minimum>=last?minimum:last;
}
void advance_character_animation_status_record(AnimationActor *actor)
{
    ActionRequest request;
    AnimationStatusSlot *entry;
    s32 next;
    AnimationStatusEvent *event;
    AnimationStatusQueue *queue=&actor->queue;
    s32 advance;
    u32 bits;
    s32 index;
    s32 last,first;
    f32 frame;
    update_character_animation_transition_status((u8 *)actor);
    if(animation_paused()||actor->state2||actor->inhibited||actor->blocked) goto end;
    index=queue->consumer;
    next=(index+1)&31;
    if(queue->slots[index].event) {
        entry=&queue->slots[index];
        bits=entry->bits;
        if(bits&1) {
            event=entry->event;
            advance=0;
            entry->bits=bits&~1u;
            goto ready;
        }
    }
    if(next==queue->producer) goto end;
    advance=1;
    entry=&queue->slots[next];
    event=entry->event;
ready:
    if(!event) goto end;
    if((event->flags&0x4000)&&F(D_00470570,s32,0x88F8)!=4) {
        FUN_001abd30(&actor->queue);
        goto end;
    }
    if(entry->bits&2) {
        if(advance) {
            actor->transform_pending=1;
            set_character_animation_transform((u8 *)actor);
            queue->consumer=next;
        }
        actor->active_event=event;
        actor->phase=0;
        actor->secondary_phase=0;
        actor->blend_start=0.01f;
        actor->blend_speed=0.1f;
        if(event->flags&0x4000) {
            request.actor=(u8 *)actor;
            request.peer=actor->peer;
            dispatch_character_action_callback(2,&request);
            goto end;
        }
        bits=actor->active_event->bits;
        if(bits&4) {
            actor->entered=1;
            actor->state1=1;
            actor->secondary_phase=0;
            actor->control=0;
            D_00468528[0]((u8 *)actor);
            record_character_animation_status_event(1,actor);
            goto end;
        }
        if(bits&0x200) {
            actor->entered=1;
            actor->state1=1;
            actor->secondary_phase=0;
            actor->control=0;
            D_00468518[0]((u8 *)actor);
            record_character_animation_status_event(1,actor);
            goto end;
        }
        if(bits&0x2000) start_character_timed_flag_state(actor->peer);
        actor->entered=1;
        actor->state1=1;
        actor->control=0;
        D_0046849C[0]((u8 *)actor);
        record_character_animation_status_event(1,actor);
        goto end;
    }
    first=event->first;
    last=event->last;
    { s32 minimum=first+1; last=minimum<last?last:minimum; }
    if(advance) {
        frame=actor->frame;
        if(frame<=(f32)first) goto end;
        if(!(frame<=(f32)last)) goto end;
    }
    if(advance) {
        actor->transform_pending=1;
        set_character_animation_transform((u8 *)actor);
        queue->consumer=next;
    }
    actor->active_event=event;
    actor->blend_start=0.01f;
    actor->blend_speed=0.1f;
    bits=actor->active_event->bits;
    if(bits&0x200) {
        actor->entered=1;
        actor->state1=1;
        actor->secondary_phase=0;
        actor->control=0;
        D_00468518[0]((u8 *)actor);
        record_character_animation_status_event(1,actor);
        goto end;
    }
    if(bits&0x2000) start_character_timed_flag_state(actor->peer);
    actor->phase=0;
    actor->secondary_phase=0;
    actor->entered=1;
    actor->state1=1;
    actor->control=0;
    D_0046849C[0]((u8 *)actor);
    record_character_animation_status_event(1,actor);
end:
    ;
}
