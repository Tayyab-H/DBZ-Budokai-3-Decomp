#include "m2c_prelude.h"

typedef struct { float a, b, c; u8 pad[0x44]; } Rec;
extern void advance_render_animation_node(void *, float);
extern void collect_render_queue_records(void *);
extern void flush_render_queue_records(void);
extern void load_default_render_state_record(Rec *);
extern void pop_render_state_mask(void);
extern void pop_render_state_record(void);
extern void push_render_state_mask(s32, s32);
extern void push_render_state_record(Rec *);
extern void set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern void FUN_00264700(void *);

void FUN_00264960(void *arg0)
{
  Rec r;
  s32 *p = (s32 *)((u8 *)arg0 + 0x30);
  s32 a;
  void *s1;
  void *s0;
  void (*cb)(void *);
  a = *(s32 *)((u8 *)arg0 + 0x34);
  D_00470704 = a;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x1000);
  D_00470238 = 0;
  load_default_render_state_record(&r);
  r.c = 7000.0f;
  push_render_state_record(&r);
  push_render_state_mask(0, -1);
  s1 = (void *)p[2];
  s0 = (void *)p[3];
  a = p[1];
  D_00470704 = a;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x1000);
  D_00470238 = 0;
  if (s1) {
    advance_render_animation_node(s1, 1.0f);
    collect_render_queue_records(s1);
  }
  if (s0) {
    advance_render_animation_node(s0, 1.0f);
    collect_render_queue_records(s0);
  }
  pop_render_state_record();
  pop_render_state_mask();
  flush_render_queue_records();
  cb = FUN_00264700;
  if (cb == 0) {
    cb = (void (*)(void *))0;
  } else {
    cb = FUN_00264700;
  }
  *(void (**)(void *))((u8 *)arg0 + 0x1C) = cb;
}
