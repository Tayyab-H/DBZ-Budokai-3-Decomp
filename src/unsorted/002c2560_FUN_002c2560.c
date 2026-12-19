#include "m2c_prelude.h"
M2C_UNK FUN_00133b50();
void FUN_0027d820(s32);
s32 FUN_0027e000();
u8 *FUN_0027e2d0(u8, u8, u8, s8, u8, u8, u8, u8);
M2C_UNK FUN_002c0860();
M2C_UNK FUN_002c0fc0();
s32 FUN_003105a0();
void advance_render_animation_node(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704, D_00470708, D_0047070C;
extern void FUN_002c2470(u8 *);
typedef struct { s32 head[3]; s32 nodes[12]; } NodeOwner;
void FUN_002c2560(u8 *arg0)
{

  u8 *p;
  s32 node;
  s32 i;
  s32 resource;
  s32 **cursor;
  f32 timer;
  void (*callback)(u8 *);
  u8 choice;
  s32 *a;
  s32 *b;
  p = *((u8 **) (arg0 + 0x30));
  resource = *((s32 *) (p + 4));
  D_00470704 = resource;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x2000);
  D_00470238 = 0;
  resource = *((s32 *) (p + 4));
  D_00470704 = resource;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x2000);
  D_00470238 = 0;
  node = *((s32 *) (p + 8));
  if (node)
  {
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
  }
  FUN_002c0860(p);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  timer = *((f32 *) (p + 0xC4));
  if (!(timer <= 0.0f))
  {
    *((f32 *) (p + 0xC4)) = timer - D_004703BC;
    return;
  }
  if (!p[0xB1])
  {
    if (!FUN_0027e000())
    {
      return;
    }
    if (FUN_003105a0() != 1)
    {
      return;
    }
    p[0xB1] = 1;
  }
  {
  s32 *table[12] = {0};
  a = &((NodeOwner *) p)->nodes[0];
  b = &((NodeOwner *) p)->nodes[1];
  table[0] = a;
  table[1] = b;
  a = (s32 *) (p + 0x14);
  b = (s32 *) (p + 0x18);
  table[2] = a;
  table[3] = b;
  a = (s32 *) (p + 0x1C);
  b = (s32 *) (p + 0x20);
  table[4] = a;
  table[5] = b;
  a = (s32 *) (p + 0x24);
  b = (s32 *) (p + 0x28);
  table[6] = a;
  table[7] = b;
  a = (s32 *) (p + 0x2C);
  b = (s32 *) (p + 0x34);
  table[8] = a;
  table[9] = b;
  a = (s32 *) (p + 0x38);
  b = (s32 *) (p + 0x30);
  table[10] = a;
  table[11] = b;
  i = 0;
  cursor = table;
  do
  {
    node = *(*cursor);
    if (node)
    {
      collect_render_node_graph(node, 1);
    }
    i++;
    *(*cursor) = 0;
    cursor++;
  }
  while (i < 12);
  }
  FUN_0027d820(0);
  choice = p[0xB4 + 2 * p[0xB2]];
  p[0xB2] = 0;
  *((u8 **) (p + 0xA0)) = FUN_0027e2d0(3, 6, 1, *((s8 *) (p + 0xB2)), choice, 0, 0, 3);
  *((f32 *) (p + 0xC4)) = 60.0f;
  p[0xAF] = 10;
  FUN_002c0fc0(p);
  callback = FUN_002c2470;
  if (&FUN_002c2470 == 0) {
    callback = 0;
  } else {
    callback = &FUN_002c2470;
  }
  *((void (**)(u8 *)) (arg0 + 0x1C)) = callback;
}
