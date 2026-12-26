#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderStateRecord RenderStateRecord;
typedef void (*SceneCallback)(void);
typedef struct RenderNodeView {u8 pad[0x30];u8 *position_record;} RenderNodeView;
typedef struct SceneState {u8 pad0[0xC];u8 *resource;u8 pad10[0x27C];RenderRecordNode *labels[2],*values[2];u8 pad29C[0x2C];RenderRecordNode *cancel,*cursor,*other[4];u8 pad2E0[0x6C];SceneCallback callback;u8 pad350[0x20];SceneCallback draw,post_draw;u8 pad378[0x10];s32 state;u8 pad38C[0xC];s32 fade_state,fade_count;u8 pad3A0[0x70];s32 toggle;} SceneState;
extern SceneState *D_00470934;
extern u8 *D_00470704;
extern s32 D_00470238,D_00470708,D_0047070C,D_00470168;
extern u16 D_00492FCE[],D_00493086[],D_00492FD2[],D_00493032[],D_0049308A[],D_004930EA[];
extern s16 D_004E05DC[];
extern f32 D_004E0614[];
extern s32 FUN_00143d60(s32,s32,s32,s32 *);
extern s32 FUN_00143f20(s32,s32,f32);
extern void FUN_002ddd40(void),FUN_002d9de0(void),FUN_002d5d70(void),FUN_002d4bc0(void);
extern void set_render_record_value(RenderRecordNode *,s32,f32);
extern void FUN_002b5fd0(u64,u8);
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *,s32);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void collect_render_queue_records(RenderRecordNode *);
static inline void restore_position(RenderRecordNode *node,const u8 *restore)
{
    if(restore!=0) {
        const u8 *source=restore;
        u8 *destination=((RenderNodeView *)node)->position_record+0x50;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(source)
                      sqc2 vf1,0(destination)}
    }
}
static inline void render_node(SceneState *state,RenderRecordNode *node,const f32 *position,const u8 *restore)
{
    u8 *resource;
    push_render_state_record(0);
    push_render_state_record(0);
    if(position!=0) apply_render_position_vector(position);
    resource=state->resource;
    D_00470704=resource;
    D_00470708=0;
    D_0047070C=0;
    set_resource_translation_context(resource,0);
    D_00470238=0;
    advance_render_animation_node(node,1.0f);
    pop_render_state_record();
    restore_position(node,restore);
    collect_render_queue_records(node);
    pop_render_state_record();
}
static inline void position_for_toggle(f32 *position,s32 toggle)
{
    if(toggle==0) {
        position[0]=0.0f;
        position[3]=1.0f;
        position[1]=0.0f;
        position[2]=0.0f;
    } else {
        position[1]=40.0f;
        position[0]=0.0f;
        position[2]=0.0f;
        position[3]=1.0f;
    }
}
void FUN_002dae10(void)
{
    union {s128 align;f32 values[4];} pos;
    SceneState *state;
    s16 *settings;
    u32 pressed;
    u32 repeat;
    s32 i;
    settings=D_004E05DC;
    state=D_00470934;
    pressed=*D_00492FCE|*D_00493086;
    repeat=(*D_00492FD2|*D_00493032)|(*D_0049308A|*D_004930EA);
    if(pressed&1) {FUN_002b5fd0((0x400000ULL<<32)|0x40000u,3);return;}
    if(repeat&0x50) {
        settings[14]++;
        settings[14]&=1;
        if(D_00470168==1) {
            for(i=0;i<2;i++) {
                set_render_record_value(state->labels[i],1,0.0f);
                set_render_record_value(state->values[i],1,0.0f);
            }
            set_render_record_value(state->other[0],1,0.0f);
            set_render_record_value(state->other[1],1,0.0f);
            set_render_record_value(state->cancel,1,0.0f);
            set_render_record_value(state->cursor,1,0.0f);
        }
    }
    position_for_toggle(pos.values,settings[14]);
    if(pressed&0x1000) {
        FUN_00143f20(0,0,*D_004E0614);
        if(!(*D_004E0614<=0.0f)) FUN_00143d60(0,0,3,0);
        set_render_record_value(state->cancel,1,0.0f);
        state->state=0;
        state->callback=FUN_002d9de0;
        FUN_002ddd40();
        state->fade_count=0;
        state->fade_state=0;
        state->draw=FUN_002d5d70;
        state->post_draw=FUN_002d4bc0;
    }
    render_node(D_00470934,state->cursor,pos.values,0);
}
