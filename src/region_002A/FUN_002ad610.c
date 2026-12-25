#include "m2c_prelude.h"
typedef struct Owner { s32 index; s32 pad[2]; s32 state; } Owner;
typedef struct Arg { Owner *owner; u8 pad[0xC]; s32 active; u8 pad2[0x16]; s8 index; s8 count; f32 time; f32 duration; s32 frame; f32 speed; } Arg;
typedef struct Item { u8 pad[0x30]; s32 a,b,c; u8 end[4]; } Item;
typedef struct Params { s32 frame; s32 unk; f32 time; f32 reset; Item *items; } Params;
typedef struct Motion { u8 pad[0x418]; s32 count; Params params; } Motion;
typedef struct Slot { u8 pad[0x3C]; Motion *motion; u8 pad2[0x2060]; s8 flag; s8 unused; s8 integer; u8 end[0x3D]; } Slot;
extern Slot D_005ABA80[][4];
void update_motion_parameter_sets(Motion *, s32);
s32 FUN_002ad610(void *state, void *context) {
    Arg *arg0 = state;
    Owner *owner;
    Slot *slot;
    Motion *motion;
    s32 frame;
    Params *params;
    s32 i;
    s32 offset;
    f32 duration;
    owner=arg0->owner;
    slot=&D_005ABA80[owner->index][arg0->index];
    duration=arg0->duration;
    if(slot->motion==0) return 3;
    if(owner->state!=3) {
        arg0->time+=arg0->speed;
        if(arg0->count==1) {
            duration-=1.0f;
            if(!(arg0->time<=duration)) {
                arg0->time-=duration;
                arg0->count--;
                arg0->active=0;
                return 1;
            }
        } else {
            if(!(arg0->time<duration)) {
                arg0->time-=duration;
                if(arg0->count!=-1) {
                    arg0->count--;
                    if(arg0->count<=0) {
                        arg0->active=0;
                        return 1;
                    }
                }
            }
        }
        motion=slot->motion;
        frame=arg0->frame;
        params=&motion->params;
        if(params->frame!=frame) {
            i=0;
            if(0<motion->count) {
                offset=0;
                do {
                    i++;
                    ((Item *)((u8 *)params->items+offset))->a=-1;
                    ((Item *)((u8 *)params->items+offset))->b=-1;
                    ((Item *)((u8 *)params->items+offset))->c=-1;
                    offset+=0x40;
                } while(i<motion->count);
            }
            params->reset=-1.0f;
        }
        params->frame=frame;
        if(slot->integer) slot->motion->params.time=(f32)(s32)arg0->time;
        else slot->motion->params.time=arg0->time;
        update_motion_parameter_sets(slot->motion,slot->flag!=0);
        slot->flag=1;
    }
    return 3;
}
