#include "m2c_prelude.h"
M2C_UNK push_render_state_record();
M2C_UNK apply_render_position_vector();
void advance_render_animation_node(s32 node, f32 speed);
M2C_UNK pop_render_state_record();
M2C_UNK collect_render_queue_records();
extern M2C_UNK D_005BCD20[];
extern void FUN_002af220();

s32 FUN_002af330(u8 *arg0, u8 *arg1)
{
  f32 vec[4];
  f32 one = 1.0f;
  u8 *entry;
  s32 index;
  u8 *params;
  s32 group;
  s32 slot;
  f32 x;
  f32 y;
  f32 z;
  u8 *base;
  base = (u8 *) D_005BCD20;
  params = *((u8 **) (arg1 + 0x2C));
  slot = *((s32 *) (params + 0x10));
  x = *((f32 *) (params + 4));
  group = *(*((s32 **) arg0));
  y = *((f32 *) (params + 0));
  index = *((s32 *) (params + 0xC));
  z = *((f32 *) (params + 8));
  *((f32 *) (arg0 + 0x30)) = z;
  vec[2] = 0.0f;
  entry = (u8 *)((slot * 0x28) + (s32)(base + (group * 0xA0)));
  vec[0] = x;
  vec[3] = one;
  vec[1] = y;
  push_render_state_record(0, base + (group * 0xA0), base, group);
  apply_render_position_vector(vec);
  advance_render_animation_node((*((s32 **) (entry + 0x20)))[index], 1.0f);
  pop_render_state_record();
  collect_render_queue_records((*((s32 **) (entry + 0x20)))[index]);
  *((void (**)()) (arg0 + 0x10)) = FUN_002af220;
  return 3;
}
