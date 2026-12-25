#include "m2c_prelude.h"

s32 FUN_002b4c80(s32);
void build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void queue_zbuf_register_update(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004707F4;
extern void FUN_0026e950(u8 *);

typedef struct { u8 pad[0x1C]; void (*fn)(u8 *); } Obj;
typedef struct { s32 idx; s32 pad; s32 cnt; } Sub;

void FUN_0026ec70(u8 *arg0)
{
  s32 a;
  u8 *p;
  Sub *s;
  a = *((s32 *) (D_004707F4 + 0x1C));
  D_00470704 = a;
  D_0047070C = 0x11401100;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x11401100);
  D_00470238 = 0;
  queue_zbuf_register_update(0, 1);
  push_render_state_record(0);
  load_default_render_state_record(0);
  p = D_004707F4;
  s = (Sub *) (p + 0x28);
  build_and_dispatch_render_records_from_source_graph(*((s32 *) ((*((s32 *) ((*((u8 **) (p + 0x18))) + 0x14))) + (s->idx * 4))), 1, ((f32) (*((s32 *) (p + 0x30)))) * D_004703BC);
  s->cnt++;
  pop_render_state_record();
  queue_zbuf_register_update(0, 0);
  if (FUN_002b4c80(0) != 4)
  {
    return;
  }
  {
    void (*f)(u8 *) = FUN_0026e950;
    ((Obj *)arg0)->fn = f == 0 ? 0 : f;
  }
}

