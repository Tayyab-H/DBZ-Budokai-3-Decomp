#include "m2c_prelude.h"
#include "render_effect_sampler.h"
typedef struct Node { u8 pad[0x10]; float time; u8 pad14[0x1c]; struct Meta *meta; } Node;
typedef struct Meta { u8 pad[8]; s32 flag; } Meta;
typedef struct Data { u8 pad[0x1c]; void **tracks; } Data;
typedef struct Context { u8 pad[8]; Data *data; } Context;
typedef struct Obj { u8 pad[0x1c]; Node *nodes[4]; u8 pad2c[8]; Node *first[2]; Node *extra; Node *last; u8 pad44[13]; u8 mode, oldmode, selected; } Obj;
extern Context *D_004707DC;
extern float D_004703BC;
void advance_render_animation_node(Node *, float);
void collect_render_queue_records(Node *);
void load_default_render_state_record(float *);
void update_render_state_record(float *);
void push_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_mask(s32,s32);
void pop_render_state_mask(void);
void sample_render_track_c_from_segment_chain(void *,float *,s32,float);
void sample_render_track_d_from_segment_chain(void *,float *,s32,float);
void FUN_00267e00(Obj *obj)
{
 float state[20];
 float a[8];
 float b[8];
 float value;
 Context *ctx = D_004707DC;
 Node *node;
 s32 i;
 s32 track;
 s32 j;
 s32 k;
 for (i=0;i<2;i++) {
  node=obj->first[i];
  if(node) { advance_render_animation_node(node,1.0f); collect_render_queue_records(node); }
 }
 node=obj->extra;
 if(node) {
  load_default_render_state_record(state);
  push_render_state_record(0);
  sample_render_track_c_from_segment_chain(ctx->data->tracks[(s32)(obj->selected+0x18)],a,-1,0.0f);
  state[0]=a[0]; state[1]=a[1]; state[2]=a[2]; state[3]=a[3];
  update_render_state_record(state);
  advance_render_animation_node(node,1.0f);
  collect_render_queue_records(node);
  pop_render_state_record();
 }
 node=obj->last;
 if(node) { advance_render_animation_node(node,1.0f); collect_render_queue_records(node); }
 if(obj->mode!=obj->oldmode) {
  obj->oldmode=obj->mode;
  for(j=0;j<4;j++) { if(obj->nodes[j]) obj->nodes[j]->time=D_004703BC; }
 }
 for(k=0;k<4;k++) {
  node=obj->nodes[k];
  if(node) {
   load_default_render_state_record(state); push_render_state_record(0);
   switch(obj->mode) {
    case 1: case 2: track=0x15; break;
    case 4: track=0x16; break;
    case 3: if(obj->selected==k) track=0x17; else track=0x16; break;
    default: track=-1; break;
   }
   if(track!=-1) {
    sample_render_track_c_from_segment_chain(ctx->data->tracks[track],b,-1,node->time);
    state[0]=b[0]; state[1]=b[1]; state[2]=b[2]; state[3]=b[3];
    sample_render_track_d_from_segment_chain(ctx->data->tracks[track],&state[4],-1,node->time);
    sample_render_effect_scale_from_segment_chain(node->time, ctx->data->tracks[track], &state[12], -1);
   }
   if(obj->selected==k) value=1.0f; else value=0.5f;
   state[6]=value; state[5]=value; state[4]=value;
   update_render_state_record(state);
   push_render_state_mask(0,-1);
   advance_render_animation_node(node,1.0f);
   node->meta->flag=1;
   collect_render_queue_records(node);
   pop_render_state_record(); pop_render_state_mask();
  }
 }
}
