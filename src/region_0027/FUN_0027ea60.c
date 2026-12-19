#include "m2c_prelude.h"
void FUN_00133b50(s32, s32);
s32 FUN_0022bf80(s32);
void advance_render_animation_node(s32, float);
s32 build_render_node_from_source(s32, float);
void collect_render_node_graph(s32, s32);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void render_record_if_active(s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_00470818;

void FUN_0027ea60(u8 *arg0)
{
  u8 *context = D_00470818;
  s32 node;
  s32 nodes[11] = {0};
  s32 i;
  s32 *p;
  s32 temp;
  nodes[0] = *((s32 *) (arg0 + 0xC));
  nodes[1] = *((s32 *) (arg0 + 0x10));
  nodes[2] = *((s32 *) (arg0 + 0x14));
  nodes[3] = *((s32 *) (arg0 + 0x18));
  nodes[4] = *((s32 *) (arg0 + 0x1C));
  nodes[5] = *((s32 *) (arg0 + 0x20));
  nodes[6] = *((s32 *) (arg0 + 0x24));
  nodes[7] = *((s32 *) (arg0 + 0x28));
  nodes[8] = *((s32 *) (arg0 + 0x2C));
  nodes[9] = *((s32 *) (arg0 + 0x30));
  nodes[10] = *((s32 *) (arg0 + 0x34));
  temp = *((s32 *) (context + 0xC));
  D_00470704 = temp;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp, 0x2000);
  D_00470238 = 0;
  i = 0;
  p = nodes;
  do
  {
    node = *p;
    if (((node == (*((s32 *) (arg0 + 0x24)))) && (!(arg0[0x3C] & 1))) && (FUN_0022bf80(node) == 0xFF))
    {
      collect_render_node_graph(node, 1);
      temp = build_render_node_from_source(*((s32 *) ((*((u8 **) ((*((u8 **) (context + 8))) + 0x14))) + 8)), 0.0f);
      *((s32 *) (arg0 + 0x24)) = temp;
      node = temp;
      arg0[0x3C] |= 1;
    }
    if (node != 0)
    {
      advance_render_animation_node(node, 1.0f);
      if (i == 0)
      {
        render_record_if_active(*((s32 *) (((u8 *) node) + 0x30)));
      }
      else
      {
        collect_render_queue_records(node);
      }
    }
    i++;
    p++;
  }
  while (i < 11);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
}

