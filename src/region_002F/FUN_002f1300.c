#include "m2c_prelude.h"
typedef struct Character Character;
typedef struct CharacterMetaControl CharacterMetaControl;
typedef struct EnqueueRenderGraph EnqueueRenderGraph;
typedef struct Obj_002F1300_a0 Obj_002F1300_a0;
typedef struct Obj_002F1300_a0_30 Obj_002F1300_a0_30;
typedef struct Obj_002F4A70_a0 Obj_002F4A70_a0;
typedef struct RenderNode RenderNode;
typedef struct RenderNode_28 RenderNode_28;
typedef struct RenderNode_2C RenderNode_2C;
typedef struct RenderNode_30 RenderNode_30;
typedef struct Tcb Tcb;
typedef struct Tcb_18 Tcb_18;

/* 0x34 bytes; used by 1 functions; e.g. arg:002F1300:arg0 */
struct Obj_002F1300_a0 {
    u8 pad_0[0x1c];
    void (*unk_1C)(); /* 0x1c */
    u8 pad_20[0x10];
    Obj_002F1300_a0_30 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_Obj_002F1300_a0[1 - 2 * (sizeof(Obj_002F1300_a0) != 0x34)];

/* 0x174 bytes; used by 1 functions; e.g. arg:002F1300:arg0>0x30 */
struct Obj_002F1300_a0_30 {
    RenderNode * unk_0; /* 0x0 */
    s32 unk_4[0x24];
    u8 pad_94[0x4];
    s32 unk_98; /* 0x98 */
    s32 unk_9C; /* 0x9c */
    u8 pad_A0[0x70];
    Obj_002F4A70_a0 * unk_110; /* 0x110 */
    Tcb * unk_114; /* 0x114 */
    s32 unk_118; /* 0x118 */
    u8 pad_11C[0xC];
    u16 unk_128[0x24];
    u8 unk_170; /* 0x170 */
    u8 pad_171[0x1];
    u8 unk_172; /* 0x172 */
    u8 pad_173[0x1];
};
typedef char dbz_size_check_Obj_002F1300_a0_30[1 - 2 * (sizeof(Obj_002F1300_a0_30) != 0x174)];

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

/* 0x60 bytes; used by 93 functions; e.g. ret:00144FC0, ret:0014DAD0, ret:0027E2D0 */
struct Tcb {
    CharacterMetaControl * unk_0; /* 0x0 */
    f32 unk_4; /* 0x4 */
    f32 unk_8; /* 0x8 */
    f32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s32 unk_14; /* 0x14 */
    Tcb_18 * unk_18; /* 0x18 */
    s8 * unk_1C; /* 0x1c */
    u8 pad_20[0x10];
    s32 unk_30; /* 0x30 */
    s32 unk_34; /* 0x34 */
    s8 * unk_38; /* 0x38 */
    Character * unk_3C; /* 0x3c */
    s32 unk_40; /* 0x40 */
    s32 unk_44; /* 0x44 */
    EnqueueRenderGraph * unk_48; /* 0x48 */
    s32 unk_4C; /* 0x4c */
    s32 unk_50; /* 0x50 */
    s32 unk_54; /* 0x54 */
    u8 pad_58[0x4];
    s32 unk_5C; /* 0x5c */
};
typedef char dbz_size_check_Tcb[1 - 2 * (sizeof(Tcb) != 0x60)];


M2C_UNK FUN_00133b50();
M2C_UNK FUN_002bd510();
M2C_UNK FUN_002bfd90();
M2C_UNK FUN_002f0bc0();
Tcb * FUN_002f4090();
s32 FUN_002f4a70();
s64 FUN_002f4a80();
M2C_UNK FUN_002f4a90();
M2C_UNK append_render_queue_record();
RenderNode * build_render_node_from_source(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0047096C;
extern void FUN_002f0fd0();
extern void FUN_002f10f0();

static inline void set_func(Obj_002F1300_a0 *obj, void (*fn)())
{
  void (*f)() = fn;
  if (!f) f = 0;
  obj->unk_1C = f;
}

void FUN_002f1300(Obj_002F1300_a0 *arg0)
{
  Obj_002F1300_a0_30 *temp_s0_2;
  Obj_002F1300_a0_30 *temp_s1;
  Obj_002F1300_a0_30 *temp_s3;
  u16 *p16;
  s32 *p32;
  Tcb *new_var;
  RenderNode *temp_a0_3;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 var_s2;
  s8 *var_v1;
  u8 *temp_s0;
  u8 *temp_s0_3;
  temp_s3 = arg0->unk_30;
  temp_s0 = D_0047096C;
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0x10));
  D_00470704 = temp_a0;
  D_0047070C = 0x5000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x5000);
  D_00470238 = 0;
  FUN_002f0bc0(temp_s3);
  var_s2 = 0;
  if (((s32) temp_s3->unk_170) < 5)
  {
    for (var_s2 = 0; var_s2 < 0x24; var_s2++)
    {
      if (temp_s3->unk_128[var_s2] != 0xFFFF)
      {
        append_render_queue_record(temp_s3->unk_4[var_s2]);
      }
    }
  }
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  if ((((s64) (FUN_002f4a80(temp_s3->unk_110) << 0x30)) >> 0x30) == 4)
  {
    temp_s3->unk_118 = 0x41A00000;
    temp_s3->unk_172 = !FUN_002f4a70(temp_s3->unk_110);
    temp_s3->unk_170 = 5;
    FUN_002f4a90(temp_s3->unk_110);
    temp_s3->unk_110 = (void *) 0;
    if (temp_s3->unk_172 != 0)
    {
      temp_s0_2 = arg0->unk_30;
      new_var = FUN_002f4090();
      temp_s0_2->unk_114 = new_var;
      set_func(arg0, FUN_002f10f0);
      return;
    }
    else
    {
      temp_s0_3 = D_0047096C;
      temp_s1 = arg0->unk_30;
      temp_a0_2 = *((s32 *) (((s8 *) temp_s0_3) + 0x10));
      D_00470704 = temp_a0_2;
      D_0047070C = 0x5000;
      D_00470708 = 0;
      set_resource_translation_context(temp_a0_2, 0x5000);
      D_00470238 = 0;
      temp_a0_3 = temp_s1->unk_0;
      if (temp_a0_3 != ((void *) 0))
      {
        collect_render_node_graph(temp_a0_3, 1);
      }
      temp_s1->unk_0 = build_render_node_from_source((*(s32 **) (*(u8 **) (temp_s0_3 + 0xC) + 0x14))[1], 0.0f);
      temp_a0_4 = temp_s1->unk_98;
      if (temp_a0_4 != 0)
      {
        collect_render_node_graph((RenderNode *) temp_a0_4, 1);
        temp_s1->unk_98 = 0;
      }
      temp_a0_5 = temp_s1->unk_9C;
      if (temp_a0_5 != 0)
      {
        collect_render_node_graph((RenderNode *) temp_a0_5, 1);
        temp_s1->unk_9C = 0;
      }
      FUN_002bd510();
      FUN_002bfd90();
      var_v1 = (s8 *)&FUN_002f0fd0;
      if (var_v1 == 0) var_v1 = 0;
      else var_v1 = (s8 *)&FUN_002f0fd0;
      arg0->unk_1C = (void (*)())var_v1;
    }
  }
}





