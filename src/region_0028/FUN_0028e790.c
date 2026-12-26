#include "m2c_prelude.h"
#include "render_node_graph.h"
typedef union {u128 align;f32 value[4];} Vector;
typedef struct {f32 value[4];u8 a,b,c,d;u32 flags;u32 extra0,extra1;} Color;
typedef struct {u8 pad[0x14];void **models;u8 gap[4];void **timelines;} Assets;
typedef struct {u16 flags;s16 next;void *resource;u32 bank;RenderRecordNode **record;u8 *extra;f32 *position;Assets *assets;f32 time;f32 *color;} Settings;
extern void *D_00470704;
extern u32 D_00470708,D_0047070C,D_00470238;
extern void set_resource_translation_context(const void *,u32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void apply_render_color_record(const Color *);
extern s32 FUN_0022bf80(RenderRecordNode *);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void collect_render_queue_records(RenderRecordNode *);
#define P(p,o) (*(u8 **)((u8*)(p)+(o)))
void FUN_0028e790(u8 *arg)
{
 Settings *s=(Settings *)(arg+0x30);
 RenderRecordNode *node=*s->record;
 u32 bank=s->bank;
 void *resource=s->resource;
 Vector pos;
 Color color;
 D_00470704=resource;D_0047070C=bank;D_00470708=0;
 set_resource_translation_context(resource,bank);
 D_00470238=0;
 if(s->position) {
   push_render_state_record(0);
   if(s->flags&1) {
      pos.value[0]=s->position[0];pos.value[1]=s->position[1];pos.value[3]=1.0f;pos.value[2]=0.0f;
      apply_render_position_vector(pos.value);
   } else {
      if(*(s32 *)((u8*)node+0xc)==1) {
        const f32 *center=s->position;
        u8 *origin=P(P(P(node,0),4),0x1c);
        f32 *dst=pos.value;
        /* VU0 macro code */
        asm volatile {
          lqc2 vf1,0(center)
          lqc2 vf2,0(origin)
          vsub.xyz vf1,vf1,vf2
          sqc2 vf1,0(dst)
        }
      } else {
        u8 *record=P(node,0);
        while(!P(record,0x10)) {
          if(P(record,4)) record=P(record,4);
          else if(P(record,8)) record=P(record,8);
          else break;
        }
        {
          u8 *origin=P(P(P(record,0x10),4),0x1c);
          const f32 *center=s->position;
          f32 *dst=pos.value;
          /* VU0 macro code */
          asm volatile {
            lqc2 vf1,0(center)
            lqc2 vf2,0(origin)
            vsub.xyz vf1,vf1,vf2
            sqc2 vf1,0(dst)
          }
        }
      }
      pos.value[2]=0.0f;
      apply_render_position_vector(pos.value);
   }
 }
 if(s->color) {
   const f32 *src;
   if(!s->position)push_render_state_record(0);
   src=s->color;
   color.value[0]=src[0];color.value[1]=src[1];color.value[2]=src[2];color.value[3]=src[3];
   color.flags=0x44;color.a=0;color.b=0;color.c=0;color.d=0;color.extra0=0;color.extra1=0;
   apply_render_color_record(&color);
 }
again:
 advance_render_animation_node(node,s->time);
 if(FUN_0022bf80(node)==0xff && s->next!=-1) {
   s16 next;
   collect_render_node_graph(node,1);
   next=s->next;
   if(next&0x8000) node=build_render_node_from_source(s->assets->models[next&0x7fff],0.0f);
   else node=acquire_render_record_node(s->assets->timelines[next],0.0f);
   *s->record=node;s->next=-1;
   goto again;
 }
 if(s->extra) {
   u8 *extra=s->extra;
   *(s16 *)(P(node,0x30)+0x18)=*(s32 *)(extra+0);
   if(!(s->flags&2)) {
     u8 *target=P(node,0x30);
     *(f32 *)(target+0x40)=*(f32 *)(extra+0x10);
     *(f32 *)(target+0x44)=*(f32 *)(extra+0x14);
     *(f32 *)(target+0x48)=*(f32 *)(extra+0x18);
     *(f32 *)(target+0x4c)=*(f32 *)(extra+0x1c);
   }
 }
 collect_render_queue_records(node);
 if(s->position || s->color)pop_render_state_record();
}
