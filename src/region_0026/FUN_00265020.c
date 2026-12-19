#include "m2c_prelude.h"
#include "render_effect_sampler.h"
typedef struct {float v[4];} Vec;
typedef struct {Vec a,b,c,d,e;} State;
typedef struct {float v[8];} Sample;
typedef struct {u8 pad[28];s32 *tracks;} Root;
typedef struct {Root *root;s32 context;u8 pad[16];u8 *main,*nodes[3];u8 pad2[8];u8 selected,count;u16 flags;u8 pad3[8];float time;} Object;
u8 *acquire_render_record_node(s32,float);
void advance_render_animation_node(u8 *,float);
void load_default_render_state_record(State *);
void sample_render_track_c_from_segment_chain(s32,void *,s32,float);
void sample_render_track_d_from_segment_chain(s32,void *,s32,float);
void apply_render_color_record(Vec *);
void update_render_state_record(State *);
void collect_render_queue_records(u8 *);
void push_render_state_record(s32);
void push_render_state_mask(s32,s32);
void pop_render_state_record(void);
void pop_render_state_mask(void);
void set_resource_translation_context(s32,s32);
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C;
extern float D_004703BC;
void FUN_00265020(Object *arg0){
 u8 *nodes[3]={0};
 State state;
 Sample final;
 Sample sample;
 u8 *node;
 s32 i,context;
 s64 index;
 float value;
 u8 *temp;
 s64 offset;
 nodes[0]=arg0->nodes[0];nodes[1]=arg0->nodes[1];nodes[2]=arg0->nodes[2];
 context=arg0->context;
 D_00470704=context;D_0047070C=0x1000;D_00470708=0;
 set_resource_translation_context(context,0x1000);D_00470238=0;
 for(i=0;i<arg0->count;i++){
 node=nodes[i];load_default_render_state_record(&state);
 if(!node)switch(i){
 case 0:index=arg0->count==2?0x6e:0x3f;
 offset=(s16)index;
 temp=acquire_render_record_node(arg0->root->tracks[offset],0.0f);arg0->nodes[0]=temp;node=temp;break;
 case 1:index=arg0->count==2?0x6f:0x40;
 offset=(s16)index;
 temp=acquire_render_record_node(arg0->root->tracks[offset],0.0f);arg0->nodes[1]=temp;node=temp;break;
 case 2:temp=acquire_render_record_node(arg0->root->tracks[0x41],0.0f);arg0->nodes[2]=temp;node=temp;break;
 }
 if(!(arg0->flags&8)){
 sample_render_track_c_from_segment_chain(arg0->root->tracks[0x3d],&sample,-1,arg0->time);
 state.a.v[0]=sample.v[0];state.a.v[1]=sample.v[1];state.a.v[2]=sample.v[2];state.a.v[3]=sample.v[3];
 sample_render_track_d_from_segment_chain(arg0->root->tracks[0x3d],&state.b,-1,arg0->time);
 sample_render_effect_scale_from_segment_chain(arg0->time, (void *)(u32)arg0->root->tracks[0x3d], &state.d, -1);
 }
 if(arg0->selected==i)value=1.0f;else value=0.5f;
 state.b.v[2]=value;state.b.v[1]=value;state.b.v[0]=value;
 if(state.b.v[3]<0.0f && !(state.b.v[3]<=1.0f))state.b.v[3]=0.0f;
 push_render_state_record(0);push_render_state_mask(0,-1);apply_render_color_record(&state.b);
 advance_render_animation_node(node,1.0f);
 *(s32 *)(*(u8 **)(node+0x30)+8)=1;
 collect_render_queue_records(node);pop_render_state_record();pop_render_state_mask();
 }
 arg0->time+=D_004703BC;
 node=arg0->main;
 if(!node){temp=acquire_render_record_node(arg0->root->tracks[0x44],0.0f);arg0->main=temp;node=temp;}
 load_default_render_state_record(&state);push_render_state_record(0);
 index=arg0->count==2?0x6e:0x3f;
 sample_render_track_c_from_segment_chain(arg0->root->tracks[(s16)index+arg0->selected],&final,-1,0.0f);
 state.a.v[0]=final.v[0];state.a.v[1]=final.v[1];state.a.v[2]=final.v[2];state.a.v[3]=final.v[3];
 update_render_state_record(&state);advance_render_animation_node(node,1.0f);collect_render_queue_records(node);pop_render_state_record();
}
