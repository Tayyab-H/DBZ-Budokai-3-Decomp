#include "m2c_prelude.h"
void advance_render_animation_node(s32, f32);
void apply_render_position_vector(f32 *);
void collect_and_render_records_for_node(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_00470910;
void FUN_002bafa0(void)
{
  f32 pos[4];
  s32 node;
  s32 i;
  s32 item;
  s32 offset;
  s32 index;
  s32 groupoffset;
  u8 *p;
  f32 new_var2;
  u8 *new_var;
  s32 resource;
  f32 x;
  resource = *((s32 *) (D_00470910 + 0x158));
  D_00470704 = resource;
  D_0047070C = 0x600000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x600000);
  D_00470238 = 0;
  node = *((s32 *) (D_00470910 + 0x1BC));
  advance_render_animation_node(node, 1.0f);
  pos[2] = 0.0f;
  pos[3] = 1.0f;
  i = 0;
  offset = 0;
  groupoffset = 0;
  do
  {
    item = *((s32 *) ((D_00470910 + offset) + 0x2B8));
    index = item * 4;
    if (item < (*((s32 *) ((D_00470910 + offset) + 0x29C))))
    {
      do
      {
        p = *((u8 **) (D_00470910 + 0x14C));
        p = *((u8 **) (p + 0x1C));
        p = *((u8 **) ((p + index) + 0xB0));
        p = *((u8 **) (p + 4));
        p = *((u8 **) (p + 0x1C));
        pos[0] = *((f32 *) p);
        ;
        new_var2 = *((f32 *) (p + 4));
        x = new_var2;
        pos[1] = (*((f32 *) (((u8 *) (groupoffset + ((s32) D_00470910))) + 0x394))) + x;
        push_render_state_record(0);
        apply_render_position_vector(pos);
        advance_render_animation_node(node, 0.0f);
        collect_and_render_records_for_node(node);
        pop_render_state_record();
        item++;
        index += 4;
      }
      while (item < (*((s32 *) (((u8 *) (offset + ((s32) D_00470910))) + 0x29C))));
    }
    i++;
    offset += 4;
    groupoffset += 0x10;
  }
  while (i < 7);
}


