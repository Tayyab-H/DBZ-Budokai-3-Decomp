#include "m2c_prelude.h"
typedef s32 RenderNode;
typedef struct Obj { s32 n0,n4,n8,n0xC,n0x10,n0x14,n0x18; u8 pad[0x18]; s32 n0x34,n0x38,n0x3C,n0x40; } Obj;
void FUN_002c0490(void *, s32);
M2C_UNK collect_render_node_graph();
s32 acquire_render_record_node(void *, float);
s32 build_render_node_from_source(void *, float);
void set_resource_translation_context(s32, s32);
void FUN_001f0830(s32,s32);
void FUN_001f0810(s32,s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_004707DC;
#define NODE(o) (arg0->n##o)
#define RES(o) (*(void **)((u8 *)*(void **)((u8 *)*(void **)(s0+8)+0x1C)+(o)))
#define CONTEXT() s0=D_004707DC; a=*(s32 *)(s0+0xC); D_00470704=a; D_0047070C=0x1000; D_00470708=0; set_resource_translation_context(a,0x1000); D_00470238=0
void FUN_002682e0(Obj *arg0) {
 u8 *s0;
 s32 i;
 s32 *p;
 s32 a;
 FUN_002c0490(*(void **)((u8 *)arg0+0x44),-1);
 *((u8 *)arg0+0x51)=4;
 CONTEXT();
 if(NODE(4)) collect_render_node_graph(NODE(4),1);
 NODE(4)=acquire_render_record_node(RES(0x20),0.0f);
 if(NODE(8)) collect_render_node_graph(NODE(8),1);
 NODE(8)=acquire_render_record_node(RES(0x14),0.0f);
 CONTEXT();
 i=0;
 p=(s32 *)arg0;
 do {
 if(p[3]) collect_render_node_graph(p[3],1);
 i++;
 p++;
 } while(i<4);
 *((u8 *)arg0+0x55)|=3;
 NODE(0xC)=build_render_node_from_source(*(void **)((u8 *)*(void **)((u8 *)*(void **)(s0+8)+0x14)+8),0.0f);
 NODE(0x10)=acquire_render_record_node(RES(0xC4),0.0f);
 NODE(0x14)=acquire_render_record_node(RES(0xAC),0.0f);
 NODE(0x18)=acquire_render_record_node(RES(0xB4),0.0f);
 CONTEXT();
 if(NODE(0x34)) collect_render_node_graph(NODE(0x34),1);
 NODE(0x34)=acquire_render_record_node(RES(0x44),0.0f);
 if(NODE(0x38)) collect_render_node_graph(NODE(0x38),1);
 NODE(0x38)=acquire_render_record_node(RES(0x50),0.0f);
 if(NODE(0x3C)) { collect_render_node_graph(NODE(0x3C),1); NODE(0x3C)=0; }
 if(NODE(0x40)) collect_render_node_graph(NODE(0x40),1);
 NODE(0x40)=acquire_render_record_node(RES(0x78),0.0f);
 FUN_001f0830(5,0);
 FUN_001f0810(10,0);
}
