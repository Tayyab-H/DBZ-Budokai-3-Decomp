#include "m2c_prelude.h"
#include "character_motion_proximity_event.h"
#include "render_data_context.h"
#include "vector_math.h"
typedef struct {u8 unknown[8];u16 flags,selector;u8 radius;} NodeDescriptor;
typedef struct MotionNode {f32 position[4];u8 pad10[0x10];NodeDescriptor *descriptor;u8 pad24[8];struct MotionNode *next;} MotionNode;
typedef struct {u8 pad[0x1A0];MotionNode *node;u8 pad1A4[8];s8 active;} MotionFields;
extern void *FUN_001ea230(void);
extern s32 evaluate_character_resource_selector(u8 *,s32);
extern void FUN_001abcc0(void *);
extern u32 apply_character_animation_distance_delta(f32,void *,u32);
void process_character_motion_event_actions(void *character_record) {
    u8 *character;
    u8 *scene;
    MotionFields *motion;
    MotionNode *node;
    const u8 *data;
    CharacterMotionProximityEvent *event;
    s32 count;
    s32 mode;
    character=(u8 *)character_record;
    scene=(u8 *)g_render_data_base;
    motion=(MotionFields *)(character+0x920);
    event=(CharacterMotionProximityEvent *)FUN_001ea230();
    mode=*(s32 *)(scene+0x88f8);
    if(mode==4 || mode==5) {
        node=motion->node;
        *(s8 *)(character+0x200e)=-1;
        if(!motion->active || !node || !event) return;
        {
            count=evaluate_character_resource_selector(character,*(s16 *)(character+0x1a58));
            while(node) {
                const NodeDescriptor *desc=node->descriptor;
                f32 radius;
                u32 raw;
                data=(const u8 *)desc+4;
                if(!(desc->flags&8)) {node=node->next;continue;}
                *(u8 *)(character+0x200e)=(u8)*(const u16 *)(data+6);
                *(u8 *)(character+0x2003)=1;
                FUN_001abcc0(*(u8 **)(character+0x1354)+0x1360);
                raw=data[8];
                if(raw) radius=0.1f*(f32)raw;
                else radius=2.0f;
                while(event) {
                    if(event->event_type==2 && count<2) {event=event->next;continue;}
                    if(event->flags&6) {event=event->next;continue;}
                    if(event->owner_id==*(s32 *)(character+0x1350)) {event=event->next;continue;}
                    {
                        f32 distance=squared_distance_between_xyz_points(node->position,(const f32 *)event);
                        f32 sum=radius+event->radius;
                        if(distance<=sum*sum) {
                            f32 value;
                            if(event->event_type==1) value=250.0f;else value=1000.0f;
                            apply_character_animation_distance_delta(-value,character,4);
                            event->callback(event->callback_argument,6,0);
                            event->flags|=2;
                        }
                    }
                    event=event->next;
                }
                node=node->next;
            }
        }
    }
}

