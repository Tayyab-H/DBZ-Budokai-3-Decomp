#include "common.h"
typedef union { u128 align; f32 v[4]; } Position;
typedef struct { u8 pad[0x30]; s32 a,b,c; u8 tail[4]; } MotionEntry;
typedef struct { s32 selector; u32 pad; f32 frame; f32 previous; MotionEntry *entries; } MotionControl;
typedef struct {u8 pad[8]; s32 count; u8 reserved[4];} MotionKeyFrame;
typedef struct {u8 pad[0x14]; MotionKeyFrame *frames;} MotionBank;
typedef struct { u8 pad[0x418]; s32 count; MotionControl controls; u8 gap[0x3c]; u8 *channels[1]; } MotionObject;
typedef struct { u32 flags; u32 unknown; s32 resource; s32 descriptor; s32 child; MotionObject *motion; u8 pad[8]; Position position; s32 last_frame; u8 tail[0x4c]; } EffectBody;
extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];
extern u8 D_00469778[];
extern u8 D_00469788[];
extern void FUN_001f1190(u8 *);
extern void FUN_001f1380(u8 *);
extern void FUN_001f1490(u8 *);
extern void FUN_001f1600(void *);
extern f32 query_collision_height(f32,f32,void *);
extern s32 get_resource_header_entry(s32,s32);
extern u8 *register_priority_ordered_record(u32,void *,s32,void (*)(u8 *),void (*)(void *));
extern void *memset_001258f8(void *,s32,s32);
extern s32 initialize_resource_descriptor(s32,s32);
extern MotionObject *create_motion_object(s32,s32,s32);
extern void populate_object_resource_match_indices(MotionObject *,s32,s32);
extern void apply_render_parameter_pair_if_second_nonzero(MotionObject *,f32,f32);
extern s32 create_ordered_resource_record_with_children(s32,s32,s32);
extern void FUN_00209a90(s32,const void *);
void FUN_001f41e0(s32 unused, const Position *pos, const Position *dir, s32 flags)
{
    Position position;
    s32 resource=D_0051CD0C[0];
    s32 first, second, third, id;
    u8 *record;
    EffectBody *body;
    MotionObject *motion;
    MotionControl *control;
    s32 selector;
    MotionObject *current_motion;
    {
        Position *dst=&position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(pos)
            sqc2 vf1, 0(dst)
        }
    }
    position.v[1]=query_collision_height(position.v[0],position.v[2],0);
    id=(D_0051CD20[0]<<7)+0x6B;
    if(flags&4) id+=0x100;
    first=get_resource_header_entry(resource,id);
    id=(D_0051CD20[0]<<7)+0x6C;
    if(flags&4) id+=0x100;
    second=get_resource_header_entry(resource,id);
    id=(D_0051CD20[0]<<7)+0x6D;
    if(flags&4) id+=0x100;
    third=get_resource_header_entry(resource,id);
    if(second && first && third) {
        record=register_priority_ordered_record(0x85000000,D_00469788,0,FUN_001f1190,(void(*)(void *))FUN_001f1380);
        *(s32 *)(record+0x20)=0x4800;
        memset_001258f8(record+0x30,0,0x80);
        body=(EffectBody *)(record+0x30);
        {
            Position *dst=&body->position;
            Position *src=&position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        body->resource=third;
        selector=0x10000;
        body->descriptor=initialize_resource_descriptor(second,0);
        body->motion=create_motion_object(body->descriptor,0,0);
        populate_object_resource_match_indices(body->motion,0,first);
        motion=body->motion;
        control=&motion->controls;
        if(motion->controls.selector!=selector) {
            for(id=0;id<motion->count;) {
                s32 entry_index=id++;
                control->entries[entry_index].a=-1;
                control->entries[entry_index].b=-1;
                control->entries[entry_index].c=-1;
            }
            control->previous=-1.0f;
        }
        control->selector=selector;
        body->motion->controls.frame=0.0f;
        apply_render_parameter_pair_if_second_nonzero(body->motion,0.0f,1.0f);
        current_motion = body->motion;
        {
            u32 key_index = selector & 0xffff;
            s32 bank_index=(selector>>16)-1;
            MotionBank *bank = *((MotionBank **) ((((u32) bank_index) << 2) + ((u8 *) (&current_motion->channels))));
            body->last_frame=(s32)((u32)bank->frames[key_index].count-1u);
        }
        body->flags=flags&2;
    }
    {s32 next_first;
    third=get_resource_header_entry(resource,0x280);
    id=(D_0051CD20[0]<<7)+0x64;
    if(flags&4) id+=0x100;
    second=get_resource_header_entry(resource,id);
    next_first=get_resource_header_entry(resource,0x204);
    if(second && third && next_first) {
        u8 *next_record;

        first=create_ordered_resource_record_with_children(second,0x02000001,0);
        FUN_00209a90(first,&position);
        next_record=register_priority_ordered_record(0x85000000,D_00469778,0,FUN_001f1490,FUN_001f1600);
        *(s32 *)(next_record+0x20)=0x4800;
        memset_001258f8(next_record+0x30,0,0x80);
        *(s32 *)(next_record+0x40)=first;
        {s32 descriptor; next_record+=0x30; descriptor=initialize_resource_descriptor(next_first,0); ((EffectBody *)next_record)->descriptor=descriptor; ((EffectBody *)next_record)->resource=third; ((EffectBody *)next_record)->flags=flags&2;}
    }
    }
}
