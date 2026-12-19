#include "m2c_prelude.h"
typedef struct Obj_002C1160_a0 Obj_002C1160_a0;
typedef struct Obj_002C29A0_a0 Obj_002C29A0_a0;
typedef struct RenderNode RenderNode;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct SceneRenderObject SceneRenderObject;
typedef struct RenderNode_28 RenderNode_28;
typedef struct RenderNode_2C RenderNode_2C;
typedef struct RenderNode_30 RenderNode_30;
typedef struct SceneEffectRender_30 SceneEffectRender_30;

/* 0xc8 bytes; used by 2 functions; e.g. arg:002C1160:arg0, arg:002C29A0:arg0>0x30 */
struct Obj_002C1160_a0 {
    s8 * unk_0; /* 0x0 */
    u8 *unk_4; /* 0x4 */
    RenderRecordNode *unk_8; /* 0x8 */
    u8 pad_C[0x18];
    RenderNode * unk_24; /* 0x24 */
    RenderNode * unk_28; /* 0x28 */
    u8 pad_2C[0x8];
    RenderNode * unk_34; /* 0x34 */
    RenderNode * unk_38; /* 0x38 */
    u8 pad_3C[0x60];
    SceneEffectRender_30 * unk_9C; /* 0x9c */
    u8 pad_A0[0xc];
    u8 unk_AC; /* 0xac */
    u8 pad_AD[0x2];
    s8 unk_AF; /* 0xaf */
    u8 pad_B0[0x14];
    s32 unk_C4; /* 0xc4 */
};
typedef char dbz_size_check_Obj_002C1160_a0[1 - 2 * (sizeof(Obj_002C1160_a0) != 0xc8)];

/* 0x34 bytes; used by 1 functions; e.g. arg:002C29A0:arg0 */
struct Obj_002C29A0_a0 {
    u8 pad_0[0x1c];
    void (*unk_1C)(); /* 0x1c */
    u8 pad_20[0x10];
    Obj_002C1160_a0 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_Obj_002C29A0_a0[1 - 2 * (sizeof(Obj_002C29A0_a0) != 0x34)];

/* 0x34 bytes; used by 18 functions; e.g. arg:0021BEA0:arg0, arg:0022C560:arg0, arg:00259CC0:arg0 */
struct RenderNode {
    s8 * unk_0; /* 0x0 */
    u8 pad_4[0x4];
    s32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    f32 unk_10; /* 0x10 */
    u8 pad_14[0x14];
    RenderNode_28 * unk_28; /* 0x28 */
    RenderNode_2C * unk_2C; /* 0x2c */
    RenderNode_30 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_RenderNode[1 - 2 * (sizeof(RenderNode) != 0x34)];


/* Warning: missing "jr $ra" in last block of FUN_002c29a0 (.L002C2FC0). */

M2C_UNK FUN_00133b50();
M2C_UNK FUN_00143d60();
s32 FUN_00143f20(s32 channel, s32 mode, f32 value);
M2C_UNK FUN_002b5fd0();
void FUN_002c0490(void *render, s64 state);
M2C_UNK FUN_002c0860();
void FUN_002c1160(SceneRenderObject *object);
RenderNode *acquire_render_record_node(s32 source, f32 value);
void advance_render_animation_node(RenderRecordNode *node, f32 t);
void collect_render_node_graph(CollectRenderNode *node, s32 remove_records);
void collect_render_queue_records(u8 *node);
void flush_render_queue_records(void);
void set_resource_translation_context(u8 *base, s32 mode);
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
extern f32 D_004E0614[];
extern void FUN_002c27b0(void *arg);
extern void FUN_002c28a0(u8 *arg);

void FUN_002c29a0(Obj_002C29A0_a0 *arg0)
{
  Obj_002C1160_a0 *temp_s0;
  RenderNode *temp_a0_13;
  RenderNode *temp_a0_15;
  RenderNode *temp_a0_3;
  RenderNode *temp_a0_4;
  RenderNode *temp_a0_5;
  RenderNode *temp_a0_9;
  u8 *temp_a0;
  u8 *temp_a0_10;
  u8 *temp_a0_11;
  u8 *temp_a0_12;
  u8 *temp_a0_14;
  u8 *temp_a0_16;
  u8 *temp_a0_17;
  u8 *temp_a0_2;
  u8 *temp_a0_6;
  u8 *temp_a0_7;
  u8 *temp_a0_8;
  int new_var;
  u8 *record_table;
  RenderRecordNode *temp_s1;
  s32 temp_v1;
  s32 temp_v1_2;
  s32 var_a0;
  void (*var_v0)();
  void (*var_v0_2)();
  temp_s0 = arg0->unk_30;
  if (((*D_00492FCE) | (*D_00493086)) & 1)
  {
    FUN_002b5fd0(0x40000 | ((0x800040 & 0xFFFFFFFFFFFFFFFFu) << 0x20), 3);
  }
  temp_v1 = (*D_00492FCE) | (*D_00493086);
  if (temp_v1 & 0x4000)
  {
    var_a0 = 1;
    if (((s32) temp_s0->unk_AC) > 0)
    {
      if ((*D_00492FC0) == 3)
      {
        if ((*D_00493078) != 3)
        {
          goto block_7;
        }
      }
      else
      {
        block_7:
        var_a0 = 0;

      }
    }
    if (var_a0 != 0)
    {

      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 3, 0);
      }
      temp_s0->unk_C4 = 0x41C80000;
      temp_s0->unk_AF = 7;
      FUN_002c0490(temp_s0->unk_9C, -1);
      FUN_002c1160((SceneRenderObject *)temp_s0);
      var_v0 = &FUN_002c27b0;
      if ((&FUN_002c27b0) == ((void *) 0))
      {
        var_v0 = (void *) 0;
      }
      arg0->unk_1C = var_v0;
    }
    else
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 6, 0);
      }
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
      temp_s0->unk_C4 = 0x41A00000;
      temp_s0->unk_AF = 8;
      FUN_002c0490(temp_s0->unk_9C, -1);
      temp_a0 = temp_s0->unk_4;
      D_00470704 = temp_a0;
      D_0047070C = 0x2000;
      D_00470708 = 0;
      set_resource_translation_context(temp_a0, 0x2000);
      D_00470238 = 0;
      temp_a0_2 = temp_s0->unk_4;
      D_00470704 = temp_a0_2;
      D_0047070C = 0x2000;
      D_00470708 = 0;
      set_resource_translation_context(temp_a0_2, 0x2000);
      D_00470238 = 0;
      temp_a0_3 = temp_s0->unk_34;
      if (temp_a0_3 != ((void *) 0))
      {
        collect_render_node_graph((CollectRenderNode *)temp_a0_3, 1);
        temp_s0->unk_34 = acquire_render_record_node((*(s32 **)(temp_s0->unk_0 + 0x1C))[0x80 / 4], 0.0f);
      }
      temp_a0_4 = temp_s0->unk_38;
      if (temp_a0_4 != ((void *) 0))
      {
        collect_render_node_graph((CollectRenderNode *)temp_a0_4, 1);
        temp_s0->unk_38 = acquire_render_record_node((*(s32 **)(temp_s0->unk_0 + 0x1C))[0x84 / 4], 0.0f);
      }
      temp_a0_5 = temp_s0->unk_28;
      if (temp_a0_5 != ((void *) 0))
      {
        collect_render_node_graph((CollectRenderNode *)temp_a0_5, 1);
      }
      temp_s0->unk_28 = acquire_render_record_node((*(s32 **)(temp_s0->unk_0 + 0x1C))[0xC0 / 4], 0.0f);
      arg0->unk_1C = (&FUN_002c28a0 == 0) ? 0 : &FUN_002c28a0;
    }
    else
    {

      temp_v1_2 = ((*D_00492FD2) | (*D_00493032)) | ((*D_0049308A) | (*D_004930EA));
      if (temp_v1_2 & 0x50)
      {

        if (temp_v1_2 & 0x10)
        {
          if (((s32) temp_s0->unk_AC) > 0)
          {
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
            {
              FUN_00143d60(0, 0, 2, 0);
            }
            temp_s0->unk_AC -= 1;
            temp_a0_6 = temp_s0->unk_4;
            D_00470704 = temp_a0_6;
            D_0047070C = 0x2000;
            D_00470708 = 0;
            set_resource_translation_context(temp_a0_6, 0x2000);
            D_00470238 = 0;
            if (temp_s0->unk_34 == ((void *) 0))
            {
              temp_s0->unk_34 = acquire_render_record_node((*(s32 **)(temp_s0->unk_0 + 0x1C))[0x70 / 4], 0.0f);
            }
            temp_a0_7 = temp_s0->unk_4;
            D_00470704 = temp_a0_7;
            D_0047070C = 0x2000;
            D_00470708 = 0;
            set_resource_translation_context(temp_a0_7, 0x2000);
            D_00470238 = 0;
            if (temp_s0->unk_38 == ((void *) 0))
            {
              temp_s0->unk_38 = acquire_render_record_node((*(s32 **)(temp_s0->unk_0 + 0x1C))[0x74 / 4], 0.0f);
            }
            if (temp_s0->unk_AC == 0)
            {
              temp_a0_8 = temp_s0->unk_4;
              D_00470704 = temp_a0_8;
              D_0047070C = 0x2000;
              D_00470708 = 0;
              set_resource_translation_context(temp_a0_8, 0x2000);
              D_00470238 = 0;
              temp_a0_9 = temp_s0->unk_34;
              if (temp_a0_9 != ((void *) 0))
              {
                collect_render_node_graph((CollectRenderNode *)temp_a0_9, 1);
              }
              temp_s0->unk_34 = acquire_render_record_node((*(s32 **)(temp_s0->unk_0 + 0x1C))[0x88 / 4], 0.0f);
            }
          }
        }
        else
        {
          if (((s32) temp_s0->unk_AC) < 7)
          {
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
            {
              FUN_00143d60(0, 0, 2, 0);
            }
            temp_s0->unk_AC += 1;
            temp_a0_10 = temp_s0->unk_4;
            D_00470704 = temp_a0_10;
            D_0047070C = 0x2000;
            D_00470708 = 0;
            set_resource_translation_context(temp_a0_10, 0x2000);
            D_00470238 = 0;
            if (temp_s0->unk_34 == ((void *) 0))
            {
              temp_s0->unk_34 = acquire_render_record_node((*(s32 **)(temp_s0->unk_0 + 0x1C))[0x70 / 4], 0.0f);
            }
            temp_a0_11 = temp_s0->unk_4;
            D_00470704 = temp_a0_11;
            D_0047070C = 0x2000;
            D_00470708 = 0;
            set_resource_translation_context(temp_a0_11, 0x2000);
            D_00470238 = 0;
            if (temp_s0->unk_38 == ((void *) 0))
            {
              temp_s0->unk_38 = acquire_render_record_node((*(s32 **)(temp_s0->unk_0 + 0x1C))[0x74 / 4], 0.0f);
            }
            if (((s32) temp_s0->unk_AC) >= 7)
            {
              temp_a0_12 = temp_s0->unk_4;
              D_00470704 = temp_a0_12;
              D_0047070C = 0x2000;
              D_00470708 = 0;
              set_resource_translation_context(temp_a0_12, 0x2000);
              D_00470238 = 0;
              temp_a0_13 = temp_s0->unk_38;
              if (temp_a0_13 != ((void *) 0))
              {
                collect_render_node_graph((CollectRenderNode *)temp_a0_13, 1);
              }
              temp_s0->unk_38 = acquire_render_record_node((*(s32 **)(temp_s0->unk_0 + 0x1C))[0x8C / 4], 0.0f);
            }
          }
        }
        temp_a0_14 = temp_s0->unk_4;
        D_00470704 = temp_a0_14;
        D_0047070C = 0x2000;
        D_00470708 = 0;
        new_var = 0x12;
        set_resource_translation_context(temp_a0_14, 0x2000);
        D_00470238 = 0;
        temp_a0_15 = temp_s0->unk_24;
        if (temp_a0_15 != ((void *) 0))
        {
          collect_render_node_graph((CollectRenderNode *)temp_a0_15, 1);
        }
        temp_s0->unk_24 = acquire_render_record_node(*(s32 *)((record_table = *(u8 **)(temp_s0->unk_0 + 0x1C)) + ((temp_s0->unk_AC + 0x12) * 4)), 0.0f);
      }
    }
  }
  temp_a0_16 = temp_s0->unk_4;
  D_00470704 = temp_a0_16;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_16, 0x2000);
  D_00470238 = 0;
  temp_a0_17 = temp_s0->unk_4;
  D_00470704 = temp_a0_17;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_17, 0x2000);
  D_00470238 = 0;
  temp_s1 = temp_s0->unk_8;
  if (temp_s1 != 0)
  {

    advance_render_animation_node(temp_s1, 1.0f);
    collect_render_queue_records((u8 *)temp_s1);
  }
  FUN_002c0860(temp_s0);
  flush_render_queue_records();
  FUN_00133b50(0, 0);
}










