#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderStateRecord RenderStateRecord;
typedef struct Record Record;
typedef void (*SceneCallback)(void *);
s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
void FUN_001f0810(s32, s32);
void FUN_001f0830(s32, s32);
void FUN_002661d0(s32, void *);
void advance_render_animation_node(RenderRecordNode *, float);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
s32 get_audio_route_state(s32);
void load_default_render_state_record(Record *);
void pop_render_state_mask(void);
void pop_render_state_record(void);
void push_render_state_mask(s32, s32);
void push_render_state_record(const RenderStateRecord *);
void set_resource_translation_context(u8 *, s32);
extern s32 D_00470238;
extern f32 D_004703BC;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C;
extern u16 D_00492FCE[], D_00493086[];
extern s8 D_004B4B66[];
extern f32 D_004E0614[];
extern void FUN_00264480(void *);
extern void FUN_00264610(void *);

void FUN_00264700(void *task)
{
  u8 *arg0 = (u8 *)task;
  u8 record[0x50];
  u8 *base;
  u8 *first;
  u8 *second;
  u8 *context;
  float timer;
  float next_timer;
  context = *((u8 **) (arg0 + 0x34));
  base = arg0 + 0x30;
  D_00470704 = context;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(context, 0x1000);
  D_00470238 = 0;
  load_default_render_state_record((Record *)record);
  *((float *) (record + 8)) = 7000.0f;
  push_render_state_record((const RenderStateRecord *)record);
  push_render_state_mask(0, -1);
  first = *((u8 **) (base + 8));
  second = *((u8 **) (base + 0xC));
  context = *((u8 **) (base + 4));
  D_00470704 = context;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(context, 0x1000);
  D_00470238 = 0;
  if (first != 0)
  {
    advance_render_animation_node((RenderRecordNode *)first, 1.0f);
    collect_render_queue_records(first);
  }
  if (second != 0)
  {
    advance_render_animation_node((RenderRecordNode *)second, 1.0f);
    collect_render_queue_records(second);
  }
  pop_render_state_record();
  pop_render_state_mask();
  flush_render_queue_records();
  if (((*D_00492FCE) | (*D_00493086)) & 0x4008)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!(*D_004E0614 <= 0.0f)) {
      FUN_00143d60(0, 0, 0, 0);
    }
    FUN_002661d0(0, base);
    *((u16 *)(base + 0x18)) |= 1U;
    *((SceneCallback *)(arg0 + 0x1C)) = (&FUN_00264480 == 0) ? 0 : &FUN_00264480;
    return;
  }
  timer = *((f32 *)(base + 0x14)) - D_004703BC;
  next_timer = timer - 1.0f;
  *((f32 *)(base + 0x14)) = timer;
  *((f32 *)(base + 0x14)) = next_timer;
  if ((next_timer <= 0.0f) || (get_audio_route_state(0) == 5))
  {
    *D_004B4B66 ^= 1;
    switch (*D_004B4B66) {
      case 0:
        FUN_001f0830(2, 0);
        break;
      case 1:
        FUN_001f0830(3, 0);
        break;
    }
    FUN_001f0810(10, 0);
    *((SceneCallback *)(arg0 + 0x1C)) = (&FUN_00264610 == 0) ? 0 : &FUN_00264610;
  }
}
