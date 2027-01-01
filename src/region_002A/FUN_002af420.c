#include "m2c_prelude.h"
void advance_render_animation_node(s32, float);
void apply_render_position_vector(void *);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_render_runtime_word_00470714(s32);
void set_resource_translation_context(s32,s32);
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C,D_004708FC;
extern u8 D_005BCD20[];
s32 FUN_002af420(u8 *arg0, u8 *arg1)
{
  s32 entry_index;
  float height;
  s32 index;
  s32 a;
  s32 b;
  s32 c;
  typedef struct { f32 height; u32 pad4; s32 index; s32 entry_index; } Params;
  const Params *args;
  u8 *entry;
  s32 i;
  s32 resource2;
  args = *((const Params **) (arg1 + 0x2c));
  entry_index = args->entry_index;
  c = *(*((s32 **) arg0));
  entry = (entry_index * 0x28) + (D_005BCD20 + (c * 0xa0));
  height = args->height;
  index = args->index;

  set_render_runtime_word_00470714(D_004708FC);
  resource2 = *((s32 *) (entry + 0x10));
  b = *((s32 *) (entry + 0x14));
  a = *((s32 *) (entry + 8));
  D_00470704 = a;
  D_0047070C = b;
  D_00470708 = resource2;
  set_resource_translation_context(a, b);
  D_00470238 = resource2;
  push_render_state_record(0);
  if (index == (-1))
  {
    for (i = 0; i < (*((s32 *) ((*((u8 **) (entry + 0xc))) + 0x18))); i++)
    {
      push_render_state_record(0);
      advance_render_animation_node((*((s32 **) (entry + 0x24)))[i], 1.0f);
      pop_render_state_record();
      collect_render_queue_records((*((s32 **) (entry + 0x24)))[i]);
    }

  }
  else
  {
    push_render_state_record(0);
    {
      union { s32 words[4]; f32 value[4]; } pos = {0};
      pos.value[2] = height;
      apply_render_position_vector(pos.value);
    }
    advance_render_animation_node((*((s32 **) (entry + 0x24)))[index], 1.0f);
    pop_render_state_record();
    collect_render_queue_records((*((s32 **) (entry + 0x24)))[index]);
  }
  pop_render_state_record();
  flush_render_queue_records();
  if ((*((float *) (arg0 + 0x30))) <= (-2.0f))
  {
    return 3;
  }
  if ((*((float *) (arg0 + 0x30))) <= 0.0f)
  {
    *((s32 *) (arg0 + 0x10)) = 0;
    return 1;
  }
  *((float *) (arg0 + 0x30)) = (*((float *) (arg0 + 0x30))) - 1.0f;
  return 3;
}


