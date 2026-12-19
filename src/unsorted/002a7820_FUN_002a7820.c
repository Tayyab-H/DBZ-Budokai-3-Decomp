#include "m2c_prelude.h"

void FUN_00133b50(s32, s32);
void FUN_002e0dd0(void);
s32 FUN_002e3ed0(void);
void advance_render_animation_node(s32, float);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_render_runtime_word_00470714(s16);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004708D0;
extern s16 D_004E05F8[];
extern void FUN_002a76e0();

typedef struct { u8 pad[0x1C]; void (*fn)(); } A;
void FUN_002a7820(A *arg0)
{
  u8 *s0;
  s32 s2;
  s32 a0;
  void *p;
  s0 = D_004708D0;
  FUN_00133b50(0, 0);
  set_render_runtime_word_00470714(*D_004E05F8);
  a0 = *((s32 *) (s0 + 0x78));
  D_00470704 = a0;
  D_0047070C = 0x890000;
  D_00470708 = 0;
  set_resource_translation_context(a0, 0x890000);
  D_00470238 = 0;
  s2 = *((s32 *) (s0 + 0x80));
  push_render_state_record(0);
  push_render_state_record(0);
  advance_render_animation_node(s2, 1.0f);
  pop_render_state_record();
  collect_render_queue_records(s2);
  pop_render_state_record();
  flush_render_queue_records();
  switch (FUN_002e3ed0())
  {
    case 4:
      FUN_002e0dd0();
      break;

    case 5:

    case 3:
      break;

    default:
      return;

  }

  p = (void *) FUN_002a76e0;
  arg0->fn = (p == 0) ? 0 : p;
  *((s32 *) (s0 + 0x98)) = 0;
}

