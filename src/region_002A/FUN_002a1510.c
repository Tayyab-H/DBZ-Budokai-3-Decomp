#include "m2c_prelude.h"

void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_render_record_value(void *, s32, f32);
void set_render_runtime_word_00470714(s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004708D0;
typedef struct { u8 pad[0x1C]; s16 word; } Runtime;
extern Runtime D_004E05DC;

static inline s16 runtime_word(volatile Runtime *p) { return p->word; }

void FUN_002a1510(u8 *arg0)
{
  u8 *temp_s0;
  u8 *dst;
  s32 temp_a0;
  volatile Runtime *runtime;
  Runtime *new_var;
  temp_s0 = D_004708D0;
  runtime = (new_var = &D_004E05DC);
  set_render_runtime_word_00470714(runtime_word(runtime));
  temp_a0 = *((s32 *) (temp_s0 + 0x50));
  D_00470704 = temp_a0;
  D_0047070C = 0x860000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x860000);
  D_00470238 = 0;
  push_render_state_record(0);
  set_render_record_value(*((void **) (temp_s0 + 0x54)), 1, (f32) (*((s32 *) (temp_s0 + 0xF4))));
  if (arg0 != 0)
  {
    dst = (*((u8 **) ((*((u8 **) (temp_s0 + 0x54))) + 0x30))) + 0x50;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(dst)
}
  }
  collect_render_queue_records(*((void **) (temp_s0 + 0x54)));
  pop_render_state_record();
  if ((*((s32 *) (temp_s0 + 0xF4))) >= 10000)
  {
    push_render_state_record(0);
    set_render_record_value(*((void **) (temp_s0 + 0x58)), 1, (f32) ((*((s32 *) (temp_s0 + 0xF4))) / 10000));
    if (arg0 != 0)
    {
      dst = (*((u8 **) ((*((u8 **) (temp_s0 + 0x58))) + 0x30))) + 0x50;
      /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(dst)
}
    }
    collect_render_queue_records(*((void **) (temp_s0 + 0x58)));
    pop_render_state_record();
  }
  flush_render_queue_records();
}

