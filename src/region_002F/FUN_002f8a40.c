#include "m2c_prelude.h"
typedef union { u128 alignment; f32 lane[4]; } Vector;
typedef struct { Vector position,scale; u8 reserved20[0x30]; } RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct { s16 active; u8 reserved02[2]; RenderRecordNode *a,*b; u8 reserved0c; s8 visible; u8 reserved0e[6]; f32 x,y; } Item;
typedef struct {
    u8 reserved00[4]; u8 *resource;
    u8 reserved08; s8 side; u8 reserved0a[2]; s8 count; u8 reserved0d; u16 size;
    u8 reserved10[8]; f32 x,y; u8 reserved20[4]; f32 scale,target,velocity;
    u8 reserved30[8];
} MenuState;
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void collect_render_queue_records(RenderRecordNode *);
extern void load_default_render_state_record(RenderStateRecord *);
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *,s32);
extern f32 D_004703BC;
extern u8 *D_00470704;
extern s32 D_00470238,D_00470708,D_0047070C;
void FUN_002f8a40(MenuState *state)
{
    RenderStateRecord render;
    Vector pos;
    Item *row;
    s32 i;
    f32 velocity=state->velocity;
    f32 zero=0.0f;
    if(velocity!=zero) {
        {f32 dt=D_004703BC; f32 step=velocity*dt; state->scale=state->scale+step;}
        if(!(state->velocity<=zero)) {
            if(!(state->scale<=state->target)) {
                state->scale=state->target;
                state->velocity=zero;
            }
        } else if(state->scale<state->target) {
            state->scale=state->target;
            state->velocity=zero;
        }
    }
    load_default_render_state_record(&render);
    { f32 scale=state->scale;
      render.scale.lane[2]=scale;
      render.scale.lane[1]=scale;
      render.scale.lane[0]=scale; }
    render.position.lane[0]=state->x;
    render.position.lane[1]=state->y;
    if(state->side==0) render.position.lane[0]-=75.0f;
    else render.position.lane[0]-=520.0f;
    push_render_state_record(&render);
    {
        s32 size=state->size;
        u8 *resource=state->resource;
        D_00470704=resource;D_0047070C=size;D_00470708=0;
        set_resource_translation_context(resource,size);
        D_00470238=0;
    }
    i=0;
    while(i<state->count) {
        row=(Item *)((u8 *)state+0x38+i*0x1c);
        if(row->active && row->visible && row->a && row->b) {
            { Vector *dest=&pos;
              /* VU0 macro code */
              asm volatile { sqc2 vf0,0(dest) }
            }
            pos.lane[0]=row->x;
            pos.lane[1]=row->y;
            pos.lane[2]=2500.0f;
            push_render_state_record(0);
            apply_render_position_vector(pos.lane);
            advance_render_animation_node(row->a,1.0f);
            collect_render_queue_records(row->a);
            advance_render_animation_node(row->b,1.0f);
            collect_render_queue_records(row->b);
            pop_render_state_record();
        }
        i++;
    }
    pop_render_state_record();
}

