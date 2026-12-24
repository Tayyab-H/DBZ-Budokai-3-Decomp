#include "m2c_prelude.h"

s32 FUN_002b0bf0(s32);
s32 FUN_002b1780(u8 *, s32);
extern u8 *D_004706CC;
static void FUN_002b1e90(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3)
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
void apply_render_effect(void *, s32, s32, s32, f32);
#define ROWS(p) (*(void ***)((p) + 0x1C))
#define EFFECT(p) (*(void **)((u8 *)(p) + 0xC))
void enqueue_render_graph_record(s32 record, s32 prepare);
void pop_render_state_mask(void);
void pop_render_state_record(void);
void prepare_and_render_timeline_record(void *timeline, f32 time);
void push_render_state_mask(s32 clear, s32 mode);
typedef struct { f32 x, y, z, w; } RenderStateVec4;
typedef struct { unsigned __int128 b, c; } RenderStatePair;
typedef struct { RenderStateVec4 a; RenderStatePair pair; RenderStateVec4 d, e; } RenderStateRecord;
void push_render_state_record(const RenderStateRecord *source);
void render_record_if_active(void *record);
void set_resource_translation_context(u8 *base, s32 mode);
extern s8 D_00455230[];
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470900;

void FUN_002b1ff0(u8 *arg0)
{
  u8 *temp_s4;
  u8 *var_s3;
  f32 var_f20;
  s32 temp_a1_2;
  s16 temp_s0_2;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a1_3;
  s32 temp_s1;
  s32 temp_s2;
  s32 temp_v0_2;
  s32 var_s0;
  s32 var_s1;
  u8 *temp_s0;
  s16 *selected_item;
  s32 new_var;
  u8 *temp_v0_3;
  temp_s4 = *((u8 **) (((s8 *) D_00470900) + 0x10));
  push_render_state_record(0);
  push_render_state_mask(0, 0);
  temp_s0 = arg0 + 0x108;
  if ((*((s32 *) (((s8 *) arg0) + 0x114))) == 0)
  {
    var_s3 = (arg0 + ((*((s32 *) (arg0 + 0x24))) * 0x1C)) + 0x48;
    new_var = *((s32 *) (((s8 *) D_00470900) + 0x14));
    temp_s2 = (s32)((u32)(*(s32 *)(arg0 + 0x10) >> 1) << 12);
    temp_s1 = ((*((s32 *) (((s8 *) D_00470900) + 0x3C))) + 0x500) + temp_s2;
    temp_a0 = new_var;
    D_00470704 = temp_a0;
    D_0047070C = temp_s1;
    D_00470708 = 0;
    set_resource_translation_context((u8 *)(u32)temp_a0, temp_s1);
    D_00470238 = 0;
    push_render_state_record(0);
    apply_render_effect(EFFECT(ROWS(temp_s4)[*(s32 *)(temp_s0 + 0)]), 0, 0, 0, (f32)*(s32 *)(temp_s0 + 8) * D_004703BC);
    prepare_and_render_timeline_record(ROWS(temp_s4)[*(s32 *)(temp_s0 + 0x10)], (f32)*(s32 *)(temp_s0 + 8) * D_004703BC);
    prepare_and_render_timeline_record(ROWS(temp_s4)[10], (f32)*(s32 *)(arg0 + 0x24));
    temp_v0_2 = *(s32 *)(var_s3 + 4);
    temp_s1 = temp_v0_2;
    var_s0 = 0;
    push_render_state_record(0);
    selected_item = &((s16 *)(var_s3 + 8))[temp_s1];
    if (FUN_002b1780(arg0, *selected_item) != 0)
    {
      var_s0 = 1;
    }
    else
    {
      if (FUN_002b0bf0(*selected_item) == 0)
      {
        var_s0 = 2;
      }
    }
    apply_render_effect(EFFECT(ROWS(temp_s4)[62]), 0, 0, 0, (f32)var_s0);
    prepare_and_render_timeline_record(ROWS(temp_s4)[61], (f32)temp_s1);
    pop_render_state_record();
    prepare_and_render_timeline_record(ROWS(temp_s4)[*(s32 *)(arg0 + 0x168)], (f32)*(s32 *)(arg0 + 0x170) * D_004703BC);
    prepare_and_render_timeline_record(ROWS(temp_s4)[*(s32 *)(arg0 + 0x198)], (f32)*(s32 *)(arg0 + 0x1A0) * D_004703BC);
    temp_a1_2 = ((s16 *)(var_s3 + 8))[*(s32 *)(var_s3 + 4)];
    if (temp_a1_2 > 0)
    {
      prepare_and_render_timeline_record(ROWS(temp_s4)[65], (f32)((s32)(*(u8 **)(D_00470900 + 0x44))[temp_a1_2] - 1));
    }
    prepare_and_render_timeline_record(ROWS(temp_s4)[D_00455230[*(s32 *)(arg0 + 0x1C)]], 0.0f);
    temp_a0_2 = *((s32 *) (((s8 *) arg0) + 8));
    temp_a1_3 = *(s32 *)(D_00470900 + 0x3C) + temp_s2;
    D_00470704 = temp_a0_2;
    D_0047070C = temp_a1_3;
    D_00470708 = 0;
    set_resource_translation_context((u8 *)(u32)temp_a0_2, temp_a1_3);
    D_00470238 = 0;
    var_s1 = 0;
    do
    {
      temp_s0_2 = *(s16 *)(var_s3 + 8);
      if (temp_s0_2 <= 0)
        break;
      var_f20 = 1.0f;
      switch (FUN_002b1780(arg0, temp_s0_2))
      {
        case 0:
          break;
        case 1:
          var_f20 *= 0.5f;
          break;
        case 2:
          var_f20 *= 0.5f;
          break;
        case 3:
          var_f20 *= 0.5f;
          break;
      }
      temp_v0_3 = (u8 *)(u32)acquire_render_record_buffer((s32)(u32)ROWS(temp_s4)[61], (f32)var_s1);
      *(s16 *)(temp_v0_3 + 0x18) = temp_s0_2;
      *(f32 *)(temp_v0_3 + 0x50) = 1.0f;
      *(f32 *)(temp_v0_3 + 0x54) = 1.0f;
      *(f32 *)(temp_v0_3 + 0x58) = 1.0f;
      *(f32 *)(temp_v0_3 + 0x5C) = var_f20;
      FUN_002b1e90(temp_v0_3, *(u8 **)(arg0 + 8), temp_s0_2, 0xC);
      *(f32 *)(temp_v0_3 + 0x38) *= 0.8f;
      *(f32 *)(temp_v0_3 + 0x34) *= 0.9f;
      *(f32 *)(temp_v0_3 + 0x3C) *= 0.9f;
      render_record_if_active(temp_v0_3);
      enqueue_render_graph_record((s32)(u32)temp_v0_3, 1);
      ++var_s1;
      var_s3 += 2;
    } while (var_s1 < 9);
    pop_render_state_record();
  }
  pop_render_state_mask();
  pop_render_state_record();
}






