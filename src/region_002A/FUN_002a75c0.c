#include "m2c_prelude.h"

void FUN_00133b50(s32, s32);
f32 FUN_002b06a0(void);
void advance_render_animation_node(s32, f32);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(s32);
void query_render_animation_mask(s32, f32);
void set_render_runtime_word_00470714(s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004708D0;
extern s16 D_004E05F8[];
extern void FUN_002a7400();

void FUN_002a75c0(void *arg0)
{
  void *var_v1;
  s32 temp_a0;
  s32 temp_s2;
  u8 *s0;
  s0 = D_004708D0;
  FUN_00133b50(0, 0);
  set_render_runtime_word_00470714(D_004E05F8[0]);
  temp_a0 = *(s32 *)(s0 + 0x78);
  D_00470704 = temp_a0;
  D_0047070C = 0x890100;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x890100);
  D_00470238 = 0;
  temp_s2 = *(s32 *)(s0 + 0x80);
  push_render_state_record(0);
  push_render_state_record(0);
  advance_render_animation_node(temp_s2, 1.0f);
  pop_render_state_record();
  collect_render_queue_records(temp_s2);
  pop_render_state_record();
  flush_render_queue_records();
  *(f32 *)(s0 + 0x98) += FUN_002b06a0();
  query_render_animation_mask((*(s32 **)(*(u8 **)(s0 + 0x74) + 0x1C))[*(s32 *)(s0 + 0x90)], *(f32 *)(s0 + 0x98));
  if (!(*(f32 *)(s0 + 0x98) < 30.0f))
  {
    var_v1 = (void *)FUN_002a7400;
    *(f32 *)(s0 + 0x98) = 0.0f;
    if (FUN_002a7400 == 0)
      var_v1 = 0;
    *(void **)((u8 *)arg0 + 0x1C) = var_v1;
  }
}
