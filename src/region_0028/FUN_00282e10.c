#include "common.h"

extern u8 *D_004706CC;
static void FUN_00282cb0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3)
{
    f32 width, height;
    s32 *table;
    table = (s32 *)*(s32 *)(arg1 + 0x14);
    table = (s32 *)((u8 *)table + (s32)arg1);
    arg1 += table[arg2 - *(s32 *)(arg1 + 0x18)];
    width = (f32)*(s16 *)(arg1 + 0x10);
    height = (f32)*(s16 *)(arg1 + 0x12);
    if (arg3 & 1) {
        *(f32 *)(arg0 + 0x34) = 0.0f;
        *(f32 *)(arg0 + 0x3C) = height * *(f32 *)(D_004706CC + 0x3C);
    } else if (arg3 & 2) {
        *(f32 *)(arg0 + 0x34) = -height * *(f32 *)(D_004706CC + 0x3C);
        *(f32 *)(arg0 + 0x3C) = 0.0f;
    } else {
        *(f32 *)(arg0 + 0x34) = (-height / 2.0f) * *(f32 *)(D_004706CC + 0x3C);
        *(f32 *)(arg0 + 0x3C) = (height / 2.0f) * *(f32 *)(D_004706CC + 0x3C);
    }
    if (arg3 & 8) {
        *(f32 *)(arg0 + 0x30) = 0.0f;
        *(f32 *)(arg0 + 0x38) = width * *(f32 *)(D_004706CC + 0x38);
    } else if (arg3 & 0x10) {
        *(f32 *)(arg0 + 0x30) = -width * *(f32 *)(D_004706CC + 0x38);
        *(f32 *)(arg0 + 0x38) = 0.0f;
    } else {
        *(f32 *)(arg0 + 0x30) = (-width / 2.0f) * *(f32 *)(D_004706CC + 0x38);
        *(f32 *)(arg0 + 0x38) = (width / 2.0f) * *(f32 *)(D_004706CC + 0x38);
    }
    *(s32 *)(arg0 + 0x40) = 0;
    *(s32 *)(arg0 + 0x44) = 0;
    *(f32 *)(arg0 + 0x48) = width;
    *(f32 *)(arg0 + 0x4C) = height;
}

s32 acquire_render_record_buffer(s32 timeline, f32 time);
void apply_render_effect(void *effect, s32 target, s32 flags, s32 mode, f32 time);
void enqueue_render_graph_record(s32 record, s32 active);
struct RenderStateRecord;
void load_default_render_state_record(struct RenderStateRecord *destination);
void pop_render_state_record(void);
void prepare_and_render_timeline_record(void *timeline, f32 time);
void push_render_state_record(const struct RenderStateRecord *source);
void queue_zbuf_register_update(s32 context, s32 masked);
void render_record_if_active(void *record);
void set_resource_translation_context(u8 *resource, s32 base);
s32 update_render_state_token_pair(s32 selector, u32 value);
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470820;
extern u8 D_004E0660[];

void FUN_00282e10(void)
{
  struct {
      s32 spA4;
      s32 spA8;
      s32 spAC;
  } frame;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  u8 *temp_s0;
  u8 *temp_v0_2;
  u32 var_s3;
  s32 temp_a0_4;
  s32 temp_a1_2;
  s32 temp_a1_3;
  s32 temp_a1_4;
  s32 temp_v0;
  s32 var_s2;
  s32 var_s5;
  s32 var_s6;
  s32 var_s1;
  s32 var_s7;
  u8 temp_v1_2;
  s32 new_var;
  u8 *temp_v0_3;
  u8 *temp_v0_4;
  u8 *temp_v0_5;
  u8 *new_var8;
  u8 *temp_v0_6;
  u8 *temp_v1;
  u8 *temp_v1_3;
  u32 var_s0;
  s32 var_fp;
  s32 temp_a1;
  queue_zbuf_register_update(0, 1);
  frame.spAC = update_render_state_token_pair(0, 0x30000);
  new_var8 = D_00470820 + 0x64;
  temp_s0 = *((u8 **) (((s8 *) D_00470820) + 0x30));
  push_render_state_record(0);
  load_default_render_state_record(0);
  push_render_state_record(0);
  apply_render_effect(*(void **)((*(u8 ***)(temp_s0 + 0x1C))[*(s32 *)new_var8] + 0xC), 0, 0, 0, (f32)*(s32 *)(new_var8 + 8) * D_004703BC);
  if ((*((s32 *) (((s8 *) D_00470820) + 0x58))) != 0)
  {
    var_s1 = *((s32 *) (((s8 *) D_00470820) + 0x5C));
    var_s2 = var_s1;
    var_s3 = (var_s1 != 0) ^ 1u;
    var_s5 = var_s1;
    var_s6 = var_s1;
    var_s7 = var_s1;
    var_fp = var_s1;
    var_s0 = var_s3;
    frame.spA8 = var_s3;
  }
  else
  {
    var_s0 = *((s32 *) (((s8 *) D_00470820) + 0x5C));
    var_s3 = var_s0 != 0;
    frame.spA8 = var_s0;
    var_s1 = var_s3 ^ 1u;
    var_s2 = var_s1;
    var_s5 = var_s1;
    var_s6 = var_s1;
    var_s7 = var_s1;
    var_fp = var_s1;
  }
  temp_a0 = *((s32 *) (((s8 *) D_00470820) + 0x48));
  if ((temp_a0 < 3) || (temp_a0 > (8 - 1)))
  {
    var_s1 = 0, var_s2 = 0, var_s5 = 0, var_s6 = 0, var_s7 = 0, var_fp = 0, var_s0 = 0, frame.spA8 = 0;
  }
  temp_v1 = D_004E0660 + *(s32 *)(D_00470820 + 0x50) * 0x28;
  temp_v0 = (*((u8 *) (((s8 *) temp_v1) + 8))) & 7;
  if (temp_v0 > 0)
  {
    frame.spA4 = temp_v0;
  }
  else
  {
    var_s1 = 0;
  }
  temp_v1_2 = *((u8 *) (((s8 *) temp_v1) + 0xB));
  if (temp_v1_2 & 1)
  {
    var_s2 = 0;
  }
  if (!(temp_v1_2 & 8))
  {
    var_s5 = 0;
  }
  temp_a0_2 = *((s32 *) (((s8 *) D_00470820) + 0x38));
  temp_a1 = (*((s32 *) (((s8 *) D_00470820) + 0x54))) + 0xF00;
  D_00470704 = temp_a0_2;
  D_0047070C = temp_a1;
  D_00470708 = 0;
  set_resource_translation_context((u8 *)temp_a0_2, temp_a1);
  D_00470238 = 0;
  prepare_and_render_timeline_record((*(void ***)(temp_s0 + 0x1C))[var_s3], 0.0f);
  temp_a0_3 = *((s32 *) (((s8 *) D_00470820) + 0x34));
  temp_a1_2 = (*((s32 *) (((s8 *) D_00470820) + 0x54))) + 0x500;
  D_00470704 = temp_a0_3;
  D_0047070C = temp_a1_2;
  D_00470708 = 0;
  set_resource_translation_context((u8 *)temp_a0_3, temp_a1_2);
  D_00470238 = 0;
  if (var_s2 != 0)
  {
    prepare_and_render_timeline_record((*(void ***)(temp_s0 + 0x1C))[8], 0.0f);
  }
  if (var_s1 != 0)
  {
    prepare_and_render_timeline_record((*(void ***)(temp_s0 + 0x1C))[7], (f32)(frame.spA4 - 1));
  }
  if (var_s5 != 0)
  {
    prepare_and_render_timeline_record((*(void ***)(temp_s0 + 0x1C))[9], 0.0f);
  }
  temp_a0_2 = *((s32 *) (((s8 *) D_00470820) + 0x3C));
  temp_a1_3 = *((s32 *) (((s8 *) D_00470820) + 0x54));
  D_0047070C = temp_a1_3;
  D_00470704 = temp_a0_2;
  D_00470708 = 0;
  set_resource_translation_context((u8 *)temp_a0_2, temp_a1_3);
  D_00470238 = 0;
  if (var_s6 != 0)
  {
    temp_v0_2 = (u8 *)acquire_render_record_buffer((*(s32 **)(temp_s0 + 0x1C))[15], 0.0f);
    *((s16 *) (((s8 *) temp_v0_2) + 0x18)) = 0;
    FUN_00282cb0(temp_v0_2, (u8 *)temp_a0_2, *((s16 *) (((s8 *) temp_v0_2) + 0x18)), 0x24);
    render_record_if_active(temp_v0_2);
    enqueue_render_graph_record((s32)temp_v0_2, 1);
  }
  if (var_s7 != 0)
  {
    temp_v0_3 = (u8 *)acquire_render_record_buffer((*(s32 **)(temp_s0 + 0x1C))[17], 0.0f);
    *((s16 *) (((s8 *) temp_v0_3) + 0x18)) = 2;
    FUN_00282cb0(temp_v0_3, (u8 *)temp_a0_2, *((s16 *) (((s8 *) temp_v0_3) + 0x18)), 9);
    render_record_if_active(temp_v0_3);
    enqueue_render_graph_record((s32)temp_v0_3, 1);
  }
  if (var_fp != 0)
  {
    temp_v0_4 = (u8 *)acquire_render_record_buffer((*(s32 **)(temp_s0 + 0x1C))[16], 0.0f);
    *((s16 *) (((s8 *) temp_v0_4) + 0x18)) = 3;
    FUN_00282cb0(temp_v0_4, (u8 *)temp_a0_2, *((s16 *) (((s8 *) temp_v0_4) + 0x18)), 9);
    render_record_if_active(temp_v0_4);
    enqueue_render_graph_record((s32)temp_v0_4, 1);
  }
  if (var_s0 != 0)
  {
    temp_v0_5 = (u8 *)acquire_render_record_buffer((*(s32 **)(temp_s0 + 0x1C))[18], 0.0f);
    *((s16 *) (((s8 *) temp_v0_5) + 0x18)) = 1;
    FUN_00282cb0(temp_v0_5, (u8 *)temp_a0_2, *((s16 *) (((s8 *) temp_v0_5) + 0x18)), 9);
    render_record_if_active(temp_v0_5);
    enqueue_render_graph_record((s32)temp_v0_5, 1);
  }
  if (frame.spA8 != 0)
  {
    temp_v0_6 = (u8 *)acquire_render_record_buffer((*(s32 **)(temp_s0 + 0x1C))[19], 0.0f);
    *((s16 *) (((s8 *) temp_v0_6) + 0x18)) = 4;
    FUN_00282cb0(temp_v0_6, (u8 *)temp_a0_2, *((s16 *) (((s8 *) temp_v0_6) + 0x18)), 9);
    render_record_if_active(temp_v0_6);
    enqueue_render_graph_record((s32)temp_v0_6, 1);
  }
  pop_render_state_record();
  temp_a0_4 = *((s32 *) (((s8 *) D_00470820) + 0x34));
  temp_a1_4 = (*((s32 *) (((s8 *) D_00470820) + 0x54))) + 0x500;
  D_00470704 = temp_a0_4;
  D_0047070C = temp_a1_4;
  D_00470708 = 0;
  set_resource_translation_context((u8 *)temp_a0_4, temp_a1_4);
  D_00470238 = 0;
  temp_v1_3 = D_00470820 + 0x94;
  if (((*((s16 *) (((s8 *) D_00470820) + 0x60))) != 0) && ((*((s32 *) (((s8 *) temp_v1_3) + 0xC))) == 0))
  {
    new_var = *((s32 *) temp_v1_3);
    prepare_and_render_timeline_record((*(void ***)(temp_s0 + 0x1C))[new_var], (f32)*(s32 *)(temp_v1_3 + 8) * D_004703BC);
  }
  pop_render_state_record();
  update_render_state_token_pair(0, frame.spAC);
  queue_zbuf_register_update(0, 0);
}









