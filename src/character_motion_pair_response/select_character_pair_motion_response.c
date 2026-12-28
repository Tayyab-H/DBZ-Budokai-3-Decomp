#include "m2c_prelude.h"
typedef union {u128 alignment; f32 f[4];} Vec;
typedef struct {s32 index;u16 flags;u8 pad06[2];u8 radius;} EventPayload;
typedef struct {u8 pad00[2];s8 type;u8 pad03;EventPayload payload;} Descriptor;
typedef struct EventNode EventNode;
struct EventNode {Vec first,second; Descriptor *descriptor;u8 pad24[8];EventNode *next;};
typedef struct {u8 pad00[0x1A0];EventNode *head;} EventState;
typedef struct {u8 pad00[0x1C];u8 *records;} MotionContainer;
typedef struct {f32 scale;u8 pad04[0x14];f32 radii[22];} RadiusData;
typedef struct Partner {u8 pad00[0x920];EventState events;MotionContainer *motion;u8 padAC8[0xEC];RadiusData *radius_data;} Partner;
typedef struct Actor {u8 pad00[0x130];Vec correction;u8 pad140[0x510];Vec points[22];u8 pad7B0[0x404];RadiusData *radius_data;u8 padBB8[0x79C];Partner *partner;u8 pad1358[0x498];Partner *selected_partner;u8 *selected_record;s16 selected;} Actor;
extern u8 *D_00470570;
extern void scale_vector4(f32,f32 *,const f32 *);
extern f32 squared_distance_between_xyz_points(const f32 *,const f32 *);
extern void remove_character_animation_event_by_type(u8 *,u32);
s32 select_character_pair_motion_response(Actor *actor) {
    u8 *radius_field;
    Vec sample,delta;
    EventNode *node;
    EventPayload *desc;
    s32 mode = *((s32 *) (0x88F8 + D_00470570));
    EventState *events=&actor->partner->events;
    if(mode!=4 && mode!=5) return 0;
    actor->selected=0;
    node=events->head; while(node) {
        Descriptor *descriptor=node->descriptor;
        f32 reach;
        s32 side,i;
        desc=&descriptor->payload;
        if(!(descriptor->payload.flags&2)) {node=node->next;continue;}
        {Vec *out=&delta;
        const Vec *b = &node->second; const Vec *a=&node->first; 
         /* VU0 macro code */
         asm volatile {
            lqc2 vf1,0(a)
            lqc2 vf2,0(b)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(out)
         }
        }
        scale_vector4(0.5f,delta.f,delta.f);
        {Vec *out=&sample;const Vec *a=&node->second;const Vec *b=&delta;
         /* VU0 macro code */
         asm volatile {
            lqc2 vf1,0(a)
            lqc2 vf2,0(b)
            vadd.xyz vf1,vf1,vf2
            sqc2 vf1,0(out)
         }
        }
        if (desc->radius) { radius_field = &desc->radius; reach = 0.1f * (f32)(u32)(u16)*radius_field; } else { reach = 2.0f; }
        reach*=actor->partner->radius_data->scale;
        for(side=0;side<2;side++) {
            for(i=0;i<22;i++) {
                if(!(actor->radius_data->radii[i]<=0.0f)) {
                    f32 dist=squared_distance_between_xyz_points(actor->points[i].f,sample.f);
                    f32 radius=reach+actor->radius_data->radii[i];
                    if(dist<=radius*radius) {
                        actor->selected_record=actor->partner->motion->records+(u32)desc->index*0x80u;
                        actor->selected_partner=actor->partner;
                        actor->selected=2;
                        remove_character_animation_event_by_type((u8 *)events,(u32)(s32)node->descriptor->type);
                        {f32 *out=actor->correction.f; f32 half=0.5f; f32 *a=actor->points[1].f; f32 *b=sample.f; u32 bits;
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
                        return 1;
                    }
                }
            }
            {Vec *out=&sample; const Vec *b=&delta;
             /* VU0 macro code */
             asm volatile {
                lqc2 vf1,0(out)
                lqc2 vf2,0(b)
                vadd.xyz vf1,vf1,vf2
                sqc2 vf1,0(out)
             }
            }
        }
        node=node->next;
    }
    return 0;
}


