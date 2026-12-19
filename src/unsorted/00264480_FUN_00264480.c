#include "m2c_prelude.h"
typedef struct { s32 a, b; float c; u8 rest[0x44]; } Rec;
s32 acquire_render_record_node(s32, float);
void advance_render_animation_node(void *, float);
void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void load_default_render_state_record(Rec *);
void pop_render_state_mask(void);
void pop_render_state_record(void);
void push_render_state_mask(s32, s32);
void push_render_state_record(Rec *);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, float);
void set_audio_route_state(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern float D_004E0610[];
extern void FUN_00264a80();
void FUN_00264480(void *arg0)
{
  Rec r;
  s32 *p = (s32 *) (((u8 *) arg0) + 0x30);
  s32 a;
  void *s1;
  void *s0;
  void (*cb)();
  a = *((s32 *) (((u8 *) arg0) + 0x34));
  D_00470704 = a;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x1000);
  D_00470238 = 0;
  load_default_render_state_record(&r);
  r.c = 7000.0f;
  push_render_state_record(&r);
  push_render_state_mask(0, -1);
  s1 = (void *) p[2];
  s0 = (void *) p[3];
  a = p[1];
  D_00470704 = a;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x1000);
  D_00470238 = 0;
  if (s1)
  {
    advance_render_animation_node(s1, 1.0f);
    collect_render_queue_records(s1);
  }
  if (s0)
  {
    advance_render_animation_node(s0, 1.0f);
    collect_render_queue_records(s0);
  }
  pop_render_state_record();
  pop_render_state_mask();
  flush_render_queue_records();
  if (!((*((u16 *) (((u8 *) p) + 0x18))) & 1))
  {
    set_audio_route_gain(0, D_004E0610[0]);
    request_audio_resource_on_route(0, 0x210AC, 0);
    set_audio_route_state(0, 0);
    p[5] = 0x453B8000;
    if (!p[3])
    {
      p[3] = acquire_render_record_node(*((s32 *) ((*((s32 *) (p[0] + 0x1C))) + 0x74)), 0.0f);
    }
    cb = FUN_00264a80;
    *((void (**)()) (((u8 *) arg0) + 0x1C)) = (cb == 0) ? 0 : cb;
  }
}

