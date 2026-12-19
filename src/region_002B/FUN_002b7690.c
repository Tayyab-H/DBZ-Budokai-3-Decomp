#include "m2c_prelude.h"

s32 FUN_0022bf80(s32);
void FUN_002b7340(u8 *);
void advance_render_animation_node(s32, float);
s32 build_render_node_from_source(s32, float);
void collect_render_node_graph(s32, s32);
void collect_render_queue_records(s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047090C;

void FUN_002b7690(u8 *arg0)
{
 u8 *context = D_0047090C;
 s32 node;
 s32 nodes[8] = {0};
 s32 i;
 s32 *p;
 s32 temp;
 nodes[0] = *(s32 *)(arg0 + 0);
 nodes[1] = *(s32 *)(arg0 + 4);
 nodes[2] = *(s32 *)(arg0 + 8);
 nodes[3] = *(s32 *)(arg0 + 0xC);
 nodes[4] = *(s32 *)(arg0 + 0x40);
 nodes[5] = *(s32 *)(arg0 + 0x44);
 nodes[6] = *(s32 *)(arg0 + 0x48);
 nodes[7] = *(s32 *)(arg0 + 0x50);
 temp = *(s32 *)(context + 0xC);
 D_00470704 = temp;
 D_0047070C = 0x1000;
 D_00470708 = 0;
 set_resource_translation_context(temp, 0x1000);
 D_00470238 = 0;
 i = 0;
 p = nodes;
 do {
  node = *p;
  if (node == *(s32 *)(arg0 + 0xC) && FUN_0022bf80(node) == 0xFF && !(arg0[0x60] & 1)) {
   collect_render_node_graph(node, 1);
   arg0[0x60] |= 1;
   temp = build_render_node_from_source(**(s32 **)(*(u8 **)(context + 8) + 0x14), 0.0f);
   *(s32 *)(arg0 + 0xC) = temp;
   node = temp;
  }
  if (node != 0) {
   advance_render_animation_node(node, 1.0f);
   collect_render_queue_records(node);
  }
  i++;
  p++;
 } while (i < 8);
 FUN_002b7340(arg0);
}
