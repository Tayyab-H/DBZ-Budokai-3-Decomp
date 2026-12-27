#include "m2c_prelude.h"
void FUN_00133b50(s32,s32);
void FUN_002987e0(s32,s32);
void FUN_0029a9f0(void);
void FUN_002a5b00(void);
f32 FUN_002b06a0(void);
void advance_render_animation_node(void *, f32);
void begin_fade_increment_with_callbacks(s32,s32,s32);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(const void *);
s32 query_render_animation_mask(void *, f32);
void rebuild_input_state_from_snapshot(void *,const void *);
void set_render_runtime_word_00470714(s32);
void set_resource_translation_context(const void *,u32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_004708D0;
extern M2C_UNK D_004B4B40[], D_004DFB19[], D_004E05DC[], D_004E6560[], D_005AB380[];
extern s32 D_005AB390[];
void FUN_002a7240(void)
{
  f32 temp_f0;
  s8 *timeline_base;
  u8 *base;
  s32 temp_a0;
  u8 *temp_s1;
  u8 *temp_s0;
  u8 *temp_s1_2;
  u8 *temp_v0;
  u8 *temp_v1;
  u8 *src;
  u8 *query_state;
  u8 *query_track;
  temp_s0 = D_004708D0;
  FUN_00133b50(0, 0);
  timeline_base = (s8 *) D_004E05DC;
  set_render_runtime_word_00470714(*((s16 *) (timeline_base + 0x1C)));
  temp_a0 = *((s32 *) (temp_s0 + 0x78));
  D_00470704 = temp_a0;
  D_0047070C = 0x890100;
  D_00470708 = 0;
  set_resource_translation_context((void *)(u32)temp_a0, 0x890100);
  D_00470238 = 0;
  temp_s1 = *((u8 **) (temp_s0 + 0x84));
  push_render_state_record(0);
  push_render_state_record(0);
  advance_render_animation_node(temp_s1, 1.0f);
  pop_render_state_record();
  collect_render_queue_records(temp_s1);
  pop_render_state_record();
  query_state = temp_s0;
  flush_render_queue_records();
  temp_f0 = FUN_002b06a0();
  *((f32 *) (temp_s0 + 0x98)) += temp_f0;
  temp_f0 = *((f32 *) (temp_s0 + 0x98));
  {
    s32 track_offset = *(s32 *)(query_state + 0x94) * 4;
    u32 table;
    query_track = *(u8 **)(temp_s0 + 0x74);
    table = *(u32 *)(query_track + 0x1C);
    query_render_animation_mask(*(void **)(table + track_offset), temp_f0);
  }
  if (!((*((f32 *) (temp_s0 + 0x98))) < 30.0f))
  {
    *((f32 *) (temp_s0 + 0x98)) = 0.0f;
    temp_s1_2 = D_004708D0;
    if ((*((s32 *) (temp_s1_2 + 8))) != 0)
    {
      FUN_002a5b00();
    }
    if ((*((s32 *) (temp_s1_2 + 0x124))) >= 0)
    {
      FUN_0029a9f0();
    }
    if ((*((s32 *) (temp_s0 + 0x7C))) != 0)
    {
      base = D_004E6560;
      temp_v0 = base + ((*((s8 *) (base + 0x2AEF0))) * 0x1210);
      temp_v1 = temp_v0 + 0x80;
      temp_v0 = temp_v1 + 0x11C0;
      src = D_005AB380;
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(temp_v0)
}
      *((s32 *) (temp_v1 + 0x11D0)) = *D_005AB390;
      begin_fade_increment_with_callbacks(10, 0, 0);
      FUN_002987e0(3, 0);
      rebuild_input_state_from_snapshot(D_004B4B40, D_004DFB19);
    }
  }
}



