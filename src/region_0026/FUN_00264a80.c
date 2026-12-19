#include "m2c_prelude.h"

s32 FUN_0022bf80(void *);
u8 *acquire_render_record_node(void *, float);
void advance_render_animation_node(void *, float);
void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void load_default_render_state_record(void *);
void pop_render_state_mask(void);
void pop_render_state_record(void);
void push_render_state_mask(s32, s32);
void push_render_state_record(void *);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern void FUN_00264960(void);

void FUN_00264a80(u8 *arg0)
{
  u8 record[0x50];
  u8 *base;
  u8 *first;
  u8 *second;
  s32 context;
  void (*callback)(void);
  context = *((s32 *) (arg0 + 0x34));
  base = arg0 + 0x30;
  D_00470704 = context;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(context, 0x1000);
  D_00470238 = 0;
  load_default_render_state_record(record);
  *((float *) (record + 8)) = 7000.0f;
  push_render_state_record(record);
  push_render_state_mask(0, -1);
  first = *((u8 **) (base + 8));
  second = *((u8 **) (base + 0xC));
  context = *((s32 *) (base + 4));
  D_00470704 = context;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(context, 0x1000);
  D_00470238 = 0;
  if (first != 0)
  {
    advance_render_animation_node(first, 1.0f);
    collect_render_queue_records(first);
  }
  if (second != 0)
  {
    advance_render_animation_node(second, 1.0f);
    collect_render_queue_records(second);
  }
  pop_render_state_record();
  pop_render_state_mask();
  flush_render_queue_records();
  if (((*D_00492FCE) | (*D_00493086)) & 8)
  {
    *((float *) ((*((u8 **) (base + 8))) + 0x10)) = 500.0f;
  }
  if (FUN_0022bf80(*((u8 **) (base + 8))) == 0xFF)
  {
    context = *((s32 *) (base + 4));
    D_00470704 = context;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(context, 0x1000);
    D_00470238 = 0;
    if ((*((u8 **) (base + 0xC))) == 0)
    {
      *((u8 **) (base + 0xC)) = acquire_render_record_node(*((void **) ((*((u8 **) ((*((u8 **) base)) + 0x1C))) + 0x74)), 0.0f);
    }
    callback = FUN_00264960;
    *((void (**)(void)) (arg0 + 0x1C)) = (callback == 0) ? 0 : callback;
  }
}

