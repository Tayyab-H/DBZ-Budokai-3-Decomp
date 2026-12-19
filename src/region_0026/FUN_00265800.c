#include "m2c_prelude.h"
typedef struct { u8 pad[0x1c]; f32 value; u8 rest[0x30]; } State;
#include "selection_menu_task.h"
typedef SelectionMenuState Object;
s32 FUN_0022bf80(s32);
void FUN_00265020(Object *);
void FUN_00265420(Object *);
void FUN_002655f0(Object *);
s32 acquire_render_record_node(s32, f32);
void advance_render_animation_node(s32, f32);
s32 build_render_node_from_source(s32, f32);
void collect_render_node_graph(s32, s32);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void load_default_render_state_record(State *);
void pop_render_state_record(void);
void push_render_state_record(State *);
void set_resource_translation_context(s32,s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
void FUN_00265800(Object *arg0) {
 State state;
 s32 context;
 s32 node;
 s32 node2;
 context = arg0->context;
 D_00470704=context; D_0047070C=0x1000; D_00470708=0;
 set_resource_translation_context(context,0x1000);
 D_00470238=0;
 load_default_render_state_record(&state);
 state.value=arg0->value;
 push_render_state_record(&state);
 advance_render_animation_node(arg0->anim,1.0f);
 collect_render_queue_records(arg0->anim);
 pop_render_state_record();
 state.value=arg0->value;
 push_render_state_record(&state);
 if (arg0->flags&0x100) {
 FUN_002655f0(arg0);
 node=arg0->node;
 context=arg0->context;
 D_00470704=context; D_0047070C=0x1000; D_00470708=0;
 set_resource_translation_context(context,0x1000);
 D_00470238=0;
 if (!(arg0->flags&2)) {
 if (!node) {
 arg0->node=acquire_render_record_node(arg0->root->resources->b,0.0f);
 node=arg0->node;
 } else if (FUN_0022bf80(node)==0xff) {
 collect_render_node_graph(node,1);
 arg0->node=build_render_node_from_source(arg0->root->source->source,0.0f);
 arg0->flags|=2;
 node=arg0->node;
 }
 }
 advance_render_animation_node(node,1.0f);
 collect_render_queue_records(node);
 FUN_00265420(arg0);
 FUN_00265020(arg0);
 node2=arg0->node2;
 context=arg0->context;
 D_00470704=context; D_0047070C=0x1000; D_00470708=0;
 set_resource_translation_context(context,0x1000);
 D_00470238=0;
 if (!node2) {
 arg0->node2=acquire_render_record_node(arg0->root->resources->a,0.0f);
 node2=arg0->node2;
 }
 advance_render_animation_node(node2,1.0f);
 collect_render_queue_records(node2);
 }
 pop_render_state_record();
 flush_render_queue_records();
}
