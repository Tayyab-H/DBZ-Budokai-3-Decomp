#include "m2c_prelude.h"
u8 *acquire_render_record_buffer(s32, f32);
u8 *build_render_node_from_source(s32, f32);
void prepare_and_render_timeline_record(s32, f32);
void apply_render_position_vector(u8 *);
#define apply_render_position_vector(p) apply_render_position_vector((u8 *)record+0x20)
void collect_and_render_records_for_node(u8 *);
void collect_render_node_graph(u8 *, s32);
void enqueue_render_graph_record(u8 *, s32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void queue_zbuf_register_update(s32, s32);
void render_record_if_active(u8 *);
void set_resource_translation_context(s32,s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern f32 D_004703BC;
extern u8 *D_00470808;
#define S(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define P(p,o) (*(u8 **)((u8 *)(p)+(o)))
typedef struct Render { u8 pad[0x20]; float position[4]; struct Render *child; struct Render *part; u8 gap[0x18]; f32 x,y,z,alpha; } Render;
#define field_0x50 x
#define field_0x54 y
#define field_0x58 z
#define field_0x5C alpha
#define F(p,o) ((p)->field_##o)
typedef struct Resources { u8 pad[0x14]; s32 *nodes; s32 unused; s32 *records; } Resources;
#define ENTRY(o,i) ((o == 0x14 ? resources->nodes : resources->records)[S(D_00470808,i)])
#define TIME(o) ((f32)S(D_00470808,o)*D_004703BC)
void FUN_00273e20(void) {
 u8 *state;
 Resources *resources;
 Render *record;
 Render *node;
 Render *part;
 f32 alpha;
 s32 context;
 context=S(D_00470808,0x2C);
 state=P(D_00470808,0x20)+0x30;
 D_00470704=context;
 D_0047070C=0x11401200;
 D_00470708=0;
 set_resource_translation_context(context,0x11401200);
 D_00470238=0;
 queue_zbuf_register_update(0,1);
 resources=*(Resources **)(D_00470808+0x28);
 push_render_state_record(0);
 load_default_render_state_record(0);
 prepare_and_render_timeline_record(ENTRY(0x1C,0x2fc),TIME(0x2f4));
 if(S(state,8)!=0) {
 prepare_and_render_timeline_record(ENTRY(0x1C,0x31c),TIME(0x324));
 record=acquire_render_record_buffer(ENTRY(0x1C,0x34c),TIME(0x354));
 push_render_state_record(0);
 apply_render_position_vector(record+0x20);
 node=build_render_node_from_source(ENTRY(0x14,0x37c),TIME(0x384));
 part=P(node,0x30);
 F(part,0x5C)=F(part,0x5C)*F(record,0x5C);
 part=P(P(node,0x2C),0x30);
 F(part,0x5C)=F(part,0x5C)*F(record,0x5C);
 pop_render_state_record();
 collect_and_render_records_for_node(node);
 alpha=F(record,0x5C);
 F(record,0x50)=1.0f;
 F(record,0x54)=1.0f;
 F(record,0x58)=1.0f;
 F(record,0x5C)=alpha;
 render_record_if_active(record);
 } else {
 record=acquire_render_record_buffer(ENTRY(0x1C,0x31c),TIME(0x324));
 prepare_and_render_timeline_record(ENTRY(0x1C,0x34c),TIME(0x354));
 push_render_state_record(0);
 apply_render_position_vector(record+0x20);
 node=build_render_node_from_source(ENTRY(0x14,0x37c),TIME(0x384));
 part=P(node,0x30);
 F(part,0x5C)=F(part,0x5C)*F(record,0x5C);
 part=P(P(node,0x2C),0x30);
 F(part,0x5C)=F(part,0x5C)*F(record,0x5C);
 pop_render_state_record();
 collect_and_render_records_for_node(node);
 alpha=F(record,0x5C);
 F(record,0x50)=1.0f;
 F(record,0x54)=1.0f;
 F(record,0x58)=1.0f;
 F(record,0x5C)=alpha;
 render_record_if_active(record);
 }
 enqueue_render_graph_record(record,1);
 collect_render_node_graph(node,1);
 prepare_and_render_timeline_record(ENTRY(0x1C,0x300),TIME(0x2f4));
 pop_render_state_record();
 queue_zbuf_register_update(0,0);
}
