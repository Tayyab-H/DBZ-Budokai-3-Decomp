#include "m2c_prelude.h"
#include <string.h>
typedef struct { u8 pad0[4]; u8 *header; u8 pad8[0xe]; u8 values[8]; u8 pad1e[0xa]; u32 points,other; u8 pad30[0x28]; void *base,*special,*points_low,*points_high,*other_low,*other_high,*items[7]; } State;
extern void FUN_003075b0(u8 *);
extern void advance_render_animation_node(void *,f32);
extern void collect_render_queue_records(void *);
extern void flush_render_queue_records(void);
extern void set_render_record_value(void *,s32,f32);
extern void set_resource_translation_context(u8 *,s32);
extern u8 *D_00470704;
extern s32 D_00470708,D_0047070C,D_00470238;
void FUN_003077e0(State *state)
{
  s32 nodes[1] = {0};
  void *node;
  s32 i;
  u32 point_total;
  u8 *cursor;
  u8 *header;
  nodes[0] = (s32) state->base;
  header = state->header;
  D_00470704 = header;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(header, 0x2000);
  D_00470238 = 0;
  for (i = 0; i < 1; i++)
  {
    node = (void *) nodes[i];
    if (node)
    {
      advance_render_animation_node(node, 1.0f);
      collect_render_queue_records(node);
    }
  }

  i = 0;
  cursor = (u8 *) state;
  do
  {
    node = *((void **) (cursor + 0x70));
    if (node)
    {
      set_render_record_value(node, 1, (f32) ((u32) state->values[i]));
      advance_render_animation_node(node, 0.0f);
      collect_render_queue_records(node);
    }
    ++i;
    cursor += 4;
  }
  while (i < 7);
  node = state->special;
  if (node)
  {
    set_render_record_value(node, 1, (f32) ((u32) state->values[7]));
    advance_render_animation_node(node, 0.0f);
    collect_render_queue_records(node);
  }
  {
    void *low = state->points_low;
    if (low)
    {
      u32 value = state->points;
      s32 remainder = (point_total = state->points) % 10000u;
      int quotient = value / 10000u;
      s32 base_value;
      if (value < 10000u)
      {
        base_value = 0;
      }
      else
      {
        base_value = 10000;
      }
      remainder += base_value;
      set_render_record_value(low, 1, (f32) remainder);
      advance_render_animation_node(low, 0.0f);
      collect_render_queue_records(low);
      if (remainder >= 10000)
      {
        node = state->points_high;
        set_render_record_value(node, 1, (f32) quotient);
        advance_render_animation_node(node, 0.0f);
        collect_render_queue_records(node);
      }
    }
  }
  {
    void *low = state->other_low;
    if (low)
    {
      u32 value = state->other;
      s32 remainder = value % 10000u;
      s32 quotient = value / 10000u;
      s32 base_value;
      if (state->other < 10000u)
      {
        base_value = 0;
      }
      else
      {
        base_value = 10000;
      }
      remainder += base_value;
      set_render_record_value(low, 1, (f32) remainder);
      advance_render_animation_node(low, 0.0f);
      collect_render_queue_records(low);
      if (remainder >= 10000)
      {
        node = state->other_high;
        set_render_record_value(node, 1, (f32) quotient);
        advance_render_animation_node(node, 0.0f);
        collect_render_queue_records(node);
      }
    }
  }
  flush_render_queue_records();
  FUN_003075b0((u8 *) state);
}

