#include "m2c_prelude.h"
typedef struct Obj_002C1320_a0 Obj_002C1320_a0;
typedef struct RenderNode RenderNode;
typedef struct RenderNode_28 RenderNode_28;
typedef struct RenderNode_2C RenderNode_2C;
typedef struct RenderNode_30 RenderNode_30;

/* 0xc8 bytes; used by 2 functions; e.g. arg:002C1320:arg0, arg:002C1CF0:arg0>0x30 */
struct Obj_002C1320_a0 {
    s8 * unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    s32 unk_8; /* 0x8 */
    RenderNode * unk_C; /* 0xc */
    RenderNode * unk_10; /* 0x10 */
    RenderNode * unk_14; /* 0x14 */
    RenderNode * unk_18; /* 0x18 */
    RenderNode * unk_1C; /* 0x1c */
    RenderNode * unk_20; /* 0x20 */
    RenderNode * unk_24; /* 0x24 */
    RenderNode * unk_28; /* 0x28 */
    RenderNode * unk_2C; /* 0x2c */
    RenderNode * unk_30; /* 0x30 */
    RenderNode * unk_34; /* 0x34 */
    RenderNode * unk_38; /* 0x38 */
    u8 pad_3C[0x64];
    s32 unk_A0; /* 0xa0 */
    u8 pad_A4[0x8];
    u8 unk_AC; /* 0xac */
    u8 pad_AD[0x2];
    s8 unk_AF; /* 0xaf */
    u8 pad_B0[0x14];
    s32 unk_C4; /* 0xc4 */
};
typedef char dbz_size_check_Obj_002C1320_a0[1 - 2 * (sizeof(Obj_002C1320_a0) != 0xc8)];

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


RenderNode * acquire_render_record_node(s32 source, f32 value);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002c1320(Obj_002C1320_a0 *arg0)
{
  RenderNode *temp_a0_10;
  RenderNode *temp_a0_11;
  RenderNode *temp_a0_12;
  u8 *new_var;
  RenderNode *temp_a0_13;
  RenderNode *temp_a0_2;
  RenderNode *temp_a0_3;
  RenderNode *temp_a0_4;
  RenderNode *temp_a0_5;
  RenderNode *temp_a0_6;
  RenderNode *temp_a0_7;
  RenderNode *temp_a0_8;
  RenderNode *temp_a0_9;
  s32 temp_a0;
  temp_a0 = arg0->unk_4;
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  temp_a0_2 = arg0->unk_C;
  if (temp_a0_2 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  arg0->unk_C = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 8), 0.0f);
  temp_a0_3 = arg0->unk_10;
  if (temp_a0_3 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_3, 1);
  }
  arg0->unk_10 = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0x10), 0.0f);
  temp_a0_4 = arg0->unk_14;
  if (temp_a0_4 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_4, 1);
  }
  arg0->unk_14 = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0x18), 0.0f);
  temp_a0_5 = arg0->unk_18;
  if (temp_a0_5 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_5, 1);
  }
  arg0->unk_18 = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0x20), 0.0f);
  temp_a0_6 = arg0->unk_1C;
  if (temp_a0_6 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_6, 1);
  }
  arg0->unk_1C = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0x30), 0.0f);
  temp_a0_7 = arg0->unk_20;
  if (temp_a0_7 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_7, 1);
  }
  arg0->unk_20 = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0xC8), 0.0f);
  temp_a0_8 = arg0->unk_24;
  if (temp_a0_8 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_8, 1);
  }
  arg0->unk_24 = acquire_render_record_node(*(s32 *)((new_var = *(u8 **)(arg0->unk_0 + 0x1C)) + ((arg0->unk_AC + 0x12) * 4)), 0.0f);
  temp_a0_9 = arg0->unk_28;
  if (temp_a0_9 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_9, 1);
  }
  arg0->unk_28 = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0xB8), 0.0f);
  temp_a0_10 = arg0->unk_2C;
  if (temp_a0_10 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_10, 1);
  }
  arg0->unk_2C = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0x28), 0.0f);
  temp_a0_11 = arg0->unk_34;
  if (temp_a0_11 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_11, 1);
  }
  if (arg0->unk_AC != 0)
  {
    arg0->unk_34 = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0x68), 0.0f);
  }
  else
  {
    arg0->unk_34 = (void *) 0;
  }
  temp_a0_12 = arg0->unk_38;
  if (temp_a0_12 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_12, 1);
  }
  if (arg0->unk_AC != 7)
  {
    arg0->unk_38 = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0x6C), 0.0f);
  }
  else
  {
    arg0->unk_38 = (void *) 0;
  }
  temp_a0_13 = arg0->unk_30;
  if (temp_a0_13 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_13, 1);
  }
  arg0->unk_30 = acquire_render_record_node(*(s32 *)(*(u8 **)(arg0->unk_0 + 0x1C) + 0x90), 0.0f);
}




