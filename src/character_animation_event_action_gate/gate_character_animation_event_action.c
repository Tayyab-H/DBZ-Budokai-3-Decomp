#include "m2c_prelude.h"
typedef struct {u8 pad0[0xE];u8 mask,threshold;u8 pad10[0xE];s16 type,alias;u8 pad22[6];} Event;
typedef struct {s32 action_id,minimum_character_selection,action_class;} ActionMap;
extern const Event D_004E0660[];
extern const ActionMap D_004693C0[];
extern u8 *D_00470570;
extern s32 evaluate_character_resource_selector(u8 *,s32);
extern s32 apply_character_animation_distance_delta(u8 *,s32,f32);
static inline s32 action_class(u8 *state) {
    s32 active_selection=*(s32 *)(state+0xBA4);
    const ActionMap *entry=D_004693C0;
    s32 current_action=*(s32 *)(state+0x1CFC);
    s32 value;
    if(active_selection<0) entry=D_004693C0;
    goto test;
loop:
    if(current_action==value&&active_selection>=entry->minimum_character_selection) {value=entry->action_class;goto done;}
    ++entry;
test:
    value=entry->action_id;
    if(value!=-1) goto loop;
    value=0;
done:
    return value;
}
s32 gate_character_animation_event_action(void *character_state,s32 event_index) {
    u8 *state=character_state;
    const Event *event;
    s32 result,type;
    u8 bit;
    if(*(s8 *)(*(u8 **)(state+0xBB0)+6)==4) return 0;
    event=D_004E0660+event_index;
    result=evaluate_character_resource_selector(state,event_index);
    if(result<=0&&event->type!=1) return 0;
    type=event->type;switch(type) {
    case 1:
        if(event->alias!=*(s32 *)(state+0xB9C)) return 0;
        break;
    case 2:
        if(action_class(state)==1) return 0;
        break;
    case 3:
        {s32 allowed; if(action_class(state)==2) allowed=0;else if(*(s8 *)(state+0x2016)!=0)allowed=0;else allowed=1; if(!allowed)return 0;}
        break;
    case 4:
        if(action_class(state)==3) return 0;
        break;
    case 6:
        bit=(u8)(1<<*(s32 *)(state+0xBA4));
        if(result<=0||!(event->mask&bit)) return 0;
        break;
    case 7:
        if(event->alias==*(s32 *)(state+0xB9C)) return 0;
        break;
    }
    bit=(u8)(1<<*(s32 *)(state+0xBA4));
    if(!(event->mask&bit)) return type!=5;
    if(apply_character_animation_distance_delta(state,2,(f32)(event->threshold*100))==0) return 1;
    return *(s16 *)(D_00470570+0x8944)!=0?1:2;
}

