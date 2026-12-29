#include "common.h"
typedef struct {u8 pad[4];s32 texture;u8 pad8[8];s32 base,selector,time_low,time_high,remaining_low,remaining_high; s32 stats[7];u8 pad44[0x14];u8 stat_values[7];u8 selection;u32 time,remaining;} SceneState;
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C;
extern void set_resource_translation_context(s32,s32);
extern void advance_render_animation_node(s32,f32);
extern void collect_render_queue_records(s32);
extern void set_render_record_value(s32,s32,f32);
extern void flush_render_queue_records(void);
extern void FUN_002eb890(SceneState *);
void FUN_002ebbd0(SceneState *state)
{
  s32 node;
  s32 i;
  u8 *nodes;
  SceneState *state_copy;
  int high_digits;
  s32 low;
  s32 high;
  unsigned int number;
  int offset;
  s32 texture = state->texture;
    long time_value;
  D_00470704 = texture;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(texture, 0x2000);
  D_00470238 = 0;
  node = state->base;
  if (node)
  {
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
  }
  state_copy = state;
  i = 0;
  nodes = (u8 *) state_copy;
  do
  {
    node = *((s32 *) (nodes + 0x28));
    if (node)
    {
      set_render_record_value(node, 1, (f32) ((u32) state->stat_values[i]));
      advance_render_animation_node(node, 0.0f);
      collect_render_queue_records(node);
    }
    ++i;
    nodes += 4;
  }
  while (i < 7);
  node = state->selector;
  if (node)
  {
    set_render_record_value(node, 1, (f32) ((u32) state->selection));
    advance_render_animation_node(node, 0.0f);
    collect_render_queue_records(node);
  }
  node = state->time_low;
  if (node)
  {
    time_value = state->time;
    offset = time_value;
    number = offset;
    low = number % 10000u;
    high = number / 10000u;
    offset = (number < 10000u) ? (0) : (10000);
    low += offset;
    set_render_record_value(node, 1, (f32) low);
    advance_render_animation_node(node, 0.0f);
    collect_render_queue_records(node);
    if (low >= 10000)
    {
      node = state->time_high;
      set_render_record_value(node, 1, (f32) high);
      advance_render_animation_node(node, 0.0f);
      collect_render_queue_records(node);
    }
  }
  node = state->remaining_low;
  if (node)
  {
    number = state->remaining;
    low = number % 10000u;
    high_digits = number / 10000u;
    high = high_digits;
    offset = (number < 10000u) ? (0) : (10000);
    low += offset;
    set_render_record_value(node, 1, (f32) low);
    advance_render_animation_node(node, 0.0f);
    collect_render_queue_records(node);
    if (low >= 10000)
    {
      node = state->remaining_high;
      set_render_record_value(node, 1, (f32) high);
      advance_render_animation_node(node, 0.0f);
      collect_render_queue_records(node);
    }
  }
  flush_render_queue_records();
  FUN_002eb890(state);
}

