#include "m2c_prelude.h"

void FUN_00133b50(s32, s32);
void FUN_001f0810(s32, s32);
void FUN_001f0830(s32, s32);
s8 FUN_0027dab0(s32);
void FUN_0027e120(s32);
void FUN_002c0860(void *);
void FUN_00304dc0(u8 *, u8);
void advance_render_animation_node(s32, float);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 D_005C4140[];
extern void FUN_002c1a00();

typedef struct {
  s32 z;
  s32 a;
  s32 b;
  u8 pad[0xA0 - 0xC];
  s32 h;
  u8 pad2[0xAB - 0xA4];
  u8 ab;
  u8 ac;
} S;

typedef struct { u8 p[0x1C]; void *f; } T;
static inline void setctx(s32 a)
{
  D_00470704 = a;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(a, 0x2000);
  D_00470238 = 0;
}

void FUN_002c1aa0(u8 *arg0)
{
  S *s;
  s32 t;
  void *v;
  s = *((S **) (arg0 + 0x30));
  setctx(s->a);
  setctx(s->a);
  t = s->b;
  if (t != 0)
  {
    advance_render_animation_node(t, 1.0f);
    collect_render_queue_records(t);
  }
  FUN_002c0860(s);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  if (FUN_0027dab0(s->h) < 7)
  {
    return;
  }
  {
    FUN_0027e120(s->h);
    s->h = 0;
    D_005C4140[0] = s->ac;
    FUN_00304dc0(D_005C4140, s->ab);
    FUN_001f0830(0x11, 0xFF);
    FUN_001f0810(0xA, 0);
    v = FUN_002c1a00;
    if (FUN_002c1a00 == 0) {
      v = 0;
    } else {
      v = FUN_002c1a00;
    }
    ((T *) arg0)->f = v;
  }
}

