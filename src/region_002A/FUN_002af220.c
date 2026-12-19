#include "m2c_prelude.h"
void advance_render_animation_node(s32, f32);
void apply_render_position_vector(f32 *);
M2C_UNK collect_render_queue_records();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
extern M2C_UNK D_005BCD20[];

s32 FUN_002af220(u8 *arg0, u8 *arg1)
{
  f32 vec[4];
  f32 one = 1.0f;
  f32 temp_f1;
  u8 *entry;
  s32 index;
  u8 *params;
  s32 group;
  s32 slot;
  f32 x;
  f32 y;
  u8 *base;
  base = (u8 *) D_005BCD20;
  params = *((u8 **) (arg1 + 0x2C));
  slot = *((s32 *) (params + 0x10));
  x = *((f32 *) (params + 0));
  group = *(*((s32 **) arg0));
  y = *((f32 *) (params + 4));
  index = *((s32 *) (params + 0xC));
  vec[2] = 0.0f;
  entry = (u8 *)((slot * 0x28) + (s32)(base + (group * 0xA0)));
  vec[3] = one;
  vec[0] = y;
  vec[1] = x;
  push_render_state_record(0, base + (group * 0xA0), base, group);
  apply_render_position_vector(vec);
  advance_render_animation_node((*((s32 **) (entry + 0x20)))[index], 1.0f);
  pop_render_state_record();
  collect_render_queue_records((*((s32 **) (entry + 0x20)))[index]);
  temp_f1 = (*((f32 *) (arg0 + 0x30))) - 1.0f;
  *((f32 *) (arg0 + 0x30)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((s32 *) (arg0 + 0x10)) = 0;
    return 1;
  }
  return 3;
}

