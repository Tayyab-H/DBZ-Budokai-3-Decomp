#include "m2c_prelude.h"

void FUN_00133b50(s32, s32);
void advance_render_animation_node(void *, f32);
void append_render_queue_record(s32);
void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_00470970;

typedef struct {
  void *node;
  s32 recs[46];
  f32 timer;
  s16 state;
  u16 ids[36];
} S;

void FUN_002f4e40(void *arg0)
{
  S *s = *(S **)((u8 *)arg0 + 0x30);
  void *g = D_00470970;
  void *node;
  s32 i;
  s32 a;
  f32 t;
  FUN_00133b50(0, 0);
  a = *(s32 *)((u8 *)g + 0xC);
  D_00470704 = a;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x6000);
  D_00470238 = 0;
  a = *(s32 *)((u8 *)D_00470970 + 0xC);
  D_00470704 = a;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x6000);
  D_00470238 = 0;
  node = s->node;
  if (node != 0) {
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
  }
  if (s->state == 2) {
    for (i = 0; i < 0x24; i++) {
      if (s->ids[i] != 0xFFFF)
        append_render_queue_record(s->recs[i]);
    }
  }
  flush_render_queue_records();
  t = s->timer - D_004703BC;
  s->timer = t;
  if (t <= 0.0f) {
    s->state = 4;
    *(s32 *)((u8 *)arg0 + 0x1C) = 0;
  }
}
