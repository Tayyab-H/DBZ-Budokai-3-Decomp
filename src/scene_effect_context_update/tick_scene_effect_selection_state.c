#include "m2c_prelude.h"
typedef struct SceneEffectRender SceneEffectRender;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct SceneEffectRender_0 SceneEffectRender_0;
typedef struct SceneEffectRender_30 SceneEffectRender_30;
typedef struct TickSceneEffect2 TickSceneEffect2;
typedef union {
    s64 packed;
    s32 id[2];
} SceneAudioIds;

/* 0x48 bytes; used by 2 functions; e.g. arg:002D0830:arg0, arg:002D0C90:arg0>0x30 */
struct SceneEffectRender {
    SceneEffectRender_0 * unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    RenderRecordNode *unk_8; /* 0x8 */
    RenderRecordNode *unk_C; /* 0xc */
    RenderRecordNode *unk_10; /* 0x10 */
    RenderRecordNode *unk_14; /* 0x14 */
    u8 pad_18[0xc];
    RenderRecordNode *unk_24; /* 0x24 */
    u8 pad_28[0x4];
    RenderRecordNode *unk_2C; /* 0x2c */
    SceneEffectRender_30 * unk_30; /* 0x30 */
    u8 pad_34[0x1];
    u8 unk_35; /* 0x35 */
    u8 pad_36[0x1];
    u8 unk_37; /* 0x37 */
    u8 pad_38[0x2];
    u8 unk_3A; /* 0x3a */
    u8 pad_3B[0x1];
    f32 unk_3C; /* 0x3c */
    s32 unk_40; /* 0x40 */
    u8 unk_44; /* 0x44 */
    u8 pad_45[0x3];
};
typedef char dbz_size_check_SceneEffectRender[1 - 2 * (sizeof(SceneEffectRender) != 0x48)];

/* 0x34 bytes; used by 1 functions; e.g. arg:002D0C90:arg0 */
struct TickSceneEffect2 {
    u8 pad_0[0x1c];
    void (*unk_1C)(u8 *); /* 0x1c */
    u8 pad_20[0x10];
    SceneEffectRender * unk_30; /* 0x30 */
};
typedef char dbz_size_check_TickSceneEffect2[1 - 2 * (sizeof(TickSceneEffect2) != 0x34)];


/* Warning: missing "jr $ra" in last block of tick_scene_effect_selection_state (.L002D1280). */

M2C_UNK FUN_00143d60();
s32 FUN_00143f20(s32, s32, f32);
M2C_UNK FUN_001f0810();
M2C_UNK FUN_001f0830();
void FUN_002b5fd0(u64 flags, s32 mode);
void FUN_002c0490(void *render, s64 state);
s32 advance_pseudorandom_state();
void advance_render_animation_node(RenderRecordNode *node, f32 t);
void apply_scene_effect_track_state(struct SceneEffectRenderContext *);
void collect_render_queue_records(u8 *node);
void flush_render_queue_records(void);
s32 get_audio_route_state();
struct SceneEffectRenderContext;
void initialize_scene_effect_render_nodes(struct SceneEffectRenderContext *);
s32 request_audio_resource_on_route(s32 route, s32 resource, s32 flags, void *table);
void set_audio_route_gain(s32 route, f32 gain);
void set_audio_route_state(s32 route, char state);
void set_resource_translation_context(u8 *base, s32 mode);
extern s64 D_00470158;
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00492FC0[];
extern u16 D_00492FCE[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern s32 D_00493078[];
extern u16 D_00493086[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];
extern f32 D_004E0618[];
extern u8 D_005C4120[];
extern s8 D_005C4121[];
extern s16 D_005C4122[];
extern s16 D_005C4124[];
extern s16 D_005C4126[];
extern s16 D_005C4128[];
extern s16 D_005C412A[];
extern s16 D_005C412C[];
extern s16 D_005C412E[];
extern s16 D_005C4130[];
extern s16 D_005C4132[];
extern s16 D_005C4134[];
extern s16 D_005C4136[];
extern s16 D_005C4138[];
extern s16 D_005C9DAA[];
extern s16 D_005C9DFA[];
extern void tick_scene_effect_render_context(u8 *task);
extern void tick_scene_effect_render_context_without_timer(u8 *task);

void tick_scene_effect_selection_state(void *update_wrapper)
{
  TickSceneEffect2 *arg0 = update_wrapper;
  u8 sp[0x10];
  unsigned short new_var2;
  int sp50;
  volatile unsigned int sp54;
  s32 sp5C;
  volatile int sp60;
  int sp70;
  s64 sp78;
  SceneEffectRender *temp_s0;
  RenderRecordNode *node;
  s32 render_index;
  RenderRecordNode **p;
  s32 *var_s1;
  s8 *var_v1;
  u8 *temp_a0;
  u8 *temp_a0_2;
  s32 temp_s1;
  s32 temp_s2;
  s16 temp_s3;
  s32 new_var3;
  s32 temp_v1;
  s32 var_a1;
  u32 var_v0_4;
  void (*var_v0)(u8 *);
  volatile char new_var;
  void (*var_v0_2)(u8 *);
  u8 temp_a2;
  u8 temp_v0;
  u8 temp_v1_2;
  u8 temp_v1_3;
  volatile unsigned int var_v0_3;
  temp_s0 = arg0->unk_30;
  if ((temp_s0->unk_44 == 0) && (get_audio_route_state(temp_s0->unk_40) == 5))
  {
    SceneAudioIds audio;
    temp_s2 = advance_pseudorandom_state(0x20) & 1;
    temp_s0->unk_3A = temp_s2 + 7;
    FUN_002c0490(temp_s0->unk_30, temp_s0->unk_3A);
    {
      u32 mode = 0x20000;
      s64 *audio_ptr = (s64 *)&audio;
      *audio_ptr = D_00470158;
      temp_s0->unk_40 = request_audio_resource_on_route(1, audio.id[temp_s2] | mode, 0, audio_ptr);
    }
    set_audio_route_gain(temp_s0->unk_40, *D_004E0618);
    set_audio_route_state(temp_s0->unk_40, 0);
    temp_s0->unk_44 = 1;
  }
  if (((*D_00492FCE) | (*D_00493086)) & 1)
  {

    FUN_002b5fd0(0x40000 | ((0x800040 & 0xFFFFFFFFFFFFFFFFu) << 0x20), 3);
  }
  temp_v1 = (*D_00492FCE) | (*D_00493086);
  if (temp_v1 & 0x4000)
  {
    temp_v1_2 = temp_s0->unk_35;
    var_a1 = 1;
    switch (temp_v1_2)
    {
      case 0:
      {
        u32 own_confirm;
        *D_005C9DAA = 0;
        own_confirm = ((*D_00492FCE) & 0x4000) != 0;
        *D_005C9DFA = -1;
        *D_004B4B63 = own_confirm ^ 1u;
        break;
      }

      case 1:
        if (((*D_00492FC0) != 3) || ((*D_00493078) != 3))
      {
        FUN_00143f20(0, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 6, 0);
        }
        var_a1 = 0;
      }
      else
      {
        *D_005C9DAA = 0;
        *D_005C9DFA = 1;
      }
        break;

      case 2:
        *D_005C9DAA = -1;
        *D_005C9DFA = -1;
        break;

    }

    if (var_a1 != 0)
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 3, 0);
      }
      FUN_002c0490(temp_s0->unk_30, -1);
      temp_a2 = temp_s0->unk_35;
      *D_005C4120 = temp_a2;
      *D_005C412C = 1;
      *D_005C4121 = 0;
      *D_005C4122 = 0;
      *D_005C4124 = 0;
      *D_005C4126 = 0;
      *D_005C4128 = 0;
      *D_005C412A = 0;
      *D_005C412E = 0;
      *D_005C4130 = 0;
      *D_005C4132 = 0;
      *D_005C4134 = 0;
      *D_005C4136 = 0;
      *D_005C4138 = 0;
      temp_s0->unk_37 = 5;
      temp_s0->unk_3C = 60.0f;
      initialize_scene_effect_render_nodes((struct SceneEffectRenderContext *)temp_s0);
      FUN_001f0830(0x18, 0);
      arg0->unk_1C = (&tick_scene_effect_render_context == 0) ? 0 : &tick_scene_effect_render_context;
    }
  }
  else
  {
    if (temp_v1 & 0x1000)
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 5, 0);
      }
      temp_s0->unk_37 = 6;
      FUN_002c0490(temp_s0->unk_30, -1);
      FUN_001f0830(5, 0);
      FUN_001f0810(0xA, 0);
      var_v0_2 = &tick_scene_effect_render_context_without_timer;
      if ((&tick_scene_effect_render_context_without_timer) == ((void *) 0))
      {
        var_v0_2 = (void *) 0;
      }
      arg0->unk_1C = var_v0_2;
    }
    else
    {
      if ((((*D_00492FD2) | (*D_00493032)) | ((*D_0049308A) | (*D_004930EA))) & 0x50)
      {

        FUN_00143f20(0, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(0, 0, 2, 0);
        }
        if (temp_s0->unk_44 == 0)
        {
          SceneAudioIds audio;
          temp_s1 = advance_pseudorandom_state(0x20) & 1;
          temp_s0->unk_3A = temp_s1 + 7;
          FUN_002c0490(temp_s0->unk_30, temp_s0->unk_3A);
          {
            u32 mode = 0x20000;
            s64 *audio_ptr = (s64 *)&audio;
            *audio_ptr = D_00470158;
            temp_s0->unk_40 = request_audio_resource_on_route(1, audio.id[temp_s1] | mode, 0, audio_ptr);
          }
          set_audio_route_gain(temp_s0->unk_40, *D_004E0618);
          set_audio_route_state(temp_s0->unk_40, 0);
          temp_s0->unk_44 = 1;
        }
        if ((((*D_00492FD2) | (*D_00493032)) | ((*D_0049308A) | (*D_004930EA))) & 0x10)
        {
          temp_v0 = temp_s0->unk_35;
          if (temp_v0 == 0)
          {
            temp_s0->unk_35 = 2;
          }
          else
          {
            temp_s0->unk_35 = temp_v0 - 1;
          }
        }
        else
        {
          temp_v1_3 = temp_s0->unk_35;
          if (temp_v1_3 == 2)
          {
            temp_s0->unk_35 = 0;
          }
          else
          {
            temp_s0->unk_35 = temp_v1_3 + 1;
          }
        }
      }
    }

  }
  temp_a0 = (u8 *)(u32)temp_s0->unk_4;
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  {
    RenderRecordNode *nodes[6] = {0};

    nodes[0] = temp_s0->unk_8;
    nodes[1] = temp_s0->unk_C;
    nodes[2] = temp_s0->unk_10;
    nodes[3] = temp_s0->unk_14;
    nodes[4] = temp_s0->unk_24;
    nodes[5] = temp_s0->unk_2C;
    temp_a0_2 = (u8 *)(u32)temp_s0->unk_4;
    D_00470704 = temp_a0_2;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0_2, 0x1000);
    D_00470238 = 0;
    for (render_index = 0, p = nodes; render_index < 6; ++render_index, ++p)
    {
      node = *p;
      if (node)
      {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
      }
    }
  }
  if (((s32) temp_s0->unk_37) >= 3)
  {
    apply_scene_effect_track_state((struct SceneEffectRenderContext *)temp_s0);
  }
  flush_render_queue_records();
}
