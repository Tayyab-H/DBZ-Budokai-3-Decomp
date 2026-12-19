#include "m2c_prelude.h"
typedef struct Obj_00266AC0_a0 Obj_00266AC0_a0;
typedef struct RenderNode RenderNode;
typedef struct RenderNode_28 RenderNode_28;
typedef struct RenderNode_2C RenderNode_2C;
typedef struct RenderNode_30 RenderNode_30;

/* 0xa0 bytes; used by 1 functions; e.g. arg:00266AC0:arg0 */
struct Obj_00266AC0_a0 {
    s8 * unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    u8 pad_8[0x44];
    RenderNode * unk_4C; /* 0x4c */
    RenderNode * unk_50; /* 0x50 */
    RenderNode * unk_54; /* 0x54 */
    RenderNode * unk_58; /* 0x58 */
    u8 pad_5C[0x20];
    RenderNode * unk_7C; /* 0x7c */
    RenderNode * unk_80; /* 0x80 */
    RenderNode * unk_84; /* 0x84 */
    RenderNode * unk_88; /* 0x88 */
    u8 pad_8C[0x8];
    s16 unk_94; /* 0x94 */
    u8 pad_96[0x6];
    s32 unk_9C; /* 0x9c */
};
typedef char dbz_size_check_Obj_00266AC0_a0[1 - 2 * (sizeof(Obj_00266AC0_a0) != 0xa0)];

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


M2C_UNK FUN_001f0810();
M2C_UNK FUN_001f0830();
RenderNode * acquire_render_record_node(s32 record, f32 value);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_00266ac0(Obj_00266AC0_a0 *arg0)
{
  RenderNode *temp_a0_10;
  RenderNode *temp_a0_11;
  RenderNode *temp_a0_2;
  RenderNode *temp_a0_3;
  RenderNode *temp_a0_4;
  RenderNode *temp_a0_5;
  RenderNode *temp_a0_7;
  RenderNode *temp_a0_8;
  s32 temp_a0;
  s32 temp_a0_6;
  s32 temp_a0_9;
  temp_a0 = arg0->unk_4;
  D_00470704 = temp_a0;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x1000);
  D_00470238 = 0;
  temp_a0_2 = arg0->unk_54;
  if (temp_a0_2 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  arg0->unk_54 = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0->unk_0) + 0x1C)))) + 0xF8)), 0.0f);
  temp_a0_3 = arg0->unk_58;
  if (temp_a0_3 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_3, 1);
  }
  arg0->unk_58 = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0->unk_0) + 0x1C)))) + 0x11C)), 0.0f);
  temp_a0_4 = arg0->unk_7C;
  if (temp_a0_4 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_4, 1);
  }
  arg0->unk_7C = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0->unk_0) + 0x1C)))) + 0xEC)), 0.0f);
  temp_a0_5 = arg0->unk_88;
  if (temp_a0_5 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_5, 1);
  }
  arg0->unk_88 = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0->unk_0) + 0x1C)))) + 0x144)), 0.0f);
  temp_a0_6 = arg0->unk_4;
  D_00470704 = temp_a0_6;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_6, 0x1000);
  D_00470238 = 0;
  temp_a0_7 = arg0->unk_80;
  if (temp_a0_7 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_7, 1);
  }
  arg0->unk_80 = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0->unk_0) + 0x1C)))) + 0x104)), 0.0f);
  temp_a0_8 = arg0->unk_84;
  if (temp_a0_8 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_8, 1);
  }
  arg0->unk_84 = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0->unk_0) + 0x1C)))) + 0x110)), 0.0f);
  temp_a0_9 = arg0->unk_4;
  D_00470704 = temp_a0_9;
  D_0047070C = 0x1000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0_9, 0x1000);
  D_00470238 = 0;
  temp_a0_10 = arg0->unk_4C;
  if (temp_a0_10 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_10, 1);
  }
  arg0->unk_4C = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0->unk_0) + 0x1C)))) + 0xAC)), 0.0f);
  temp_a0_11 = arg0->unk_50;
  if (temp_a0_11 != ((void *) 0))
  {
    collect_render_node_graph(temp_a0_11, 1);
  }
  arg0->unk_50 = acquire_render_record_node(*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0->unk_0) + 0x1C)))) + 0xB8)), 0.0f);
  arg0->unk_9C = 0;
  arg0->unk_94 = 4;
  FUN_001f0830(4, 1);
  FUN_001f0810(0xA, 0);
}


