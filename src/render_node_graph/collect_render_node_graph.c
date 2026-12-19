#include "m2c_prelude.h"
typedef struct CollectRenderNode CollectRenderNode;
typedef struct CollectRenderNode_28 CollectRenderNode_28;
typedef struct CollectRenderNode_28_28 CollectRenderNode_28_28;
typedef struct CollectRenderNode_28_2C CollectRenderNode_28_2C;
typedef struct CollectRenderNode_2C CollectRenderNode_2C;
typedef struct CollectRenderNode_2C_28 CollectRenderNode_2C_28;
typedef struct CollectRenderNode_2C_2C CollectRenderNode_2C_2C;

/* 0x34 bytes; used by 1 functions; e.g. arg:0022D0E0:arg0 */
struct CollectRenderNode {
    u8 pad_0[0x28];
    CollectRenderNode_28 * unk_28; /* 0x28 */
    CollectRenderNode_2C * unk_2C; /* 0x2c */
    s32 unk_30; /* 0x30 */
};
typedef char dbz_size_check_CollectRenderNode[1 - 2 * (sizeof(CollectRenderNode) != 0x34)];

/* 0x34 bytes; used by 1 functions; e.g. arg:0022D0E0:arg0>0x28 */
struct CollectRenderNode_28 {
    u8 pad_0[0x28];
    CollectRenderNode_28_28 * unk_28; /* 0x28 */
    CollectRenderNode_28_2C * unk_2C; /* 0x2c */
    s32 unk_30; /* 0x30 */
};
typedef char dbz_size_check_CollectRenderNode_28[1 - 2 * (sizeof(CollectRenderNode_28) != 0x34)];

/* 0x34 bytes; used by 1 functions; e.g. arg:0022D0E0:arg0>0x28>0x28 */
struct CollectRenderNode_28_28 {
    u8 pad_0[0x28];
    s32 unk_28; /* 0x28 */
    s32 unk_2C; /* 0x2c */
    s32 unk_30; /* 0x30 */
};
typedef char dbz_size_check_CollectRenderNode_28_28[1 - 2 * (sizeof(CollectRenderNode_28_28) != 0x34)];

/* 0x34 bytes; used by 1 functions; e.g. arg:0022D0E0:arg0>0x28>0x2c */
struct CollectRenderNode_28_2C {
    u8 pad_0[0x28];
    s32 unk_28; /* 0x28 */
    s32 unk_2C; /* 0x2c */
    s32 unk_30; /* 0x30 */
};
typedef char dbz_size_check_CollectRenderNode_28_2C[1 - 2 * (sizeof(CollectRenderNode_28_2C) != 0x34)];

/* 0x34 bytes; used by 1 functions; e.g. arg:0022D0E0:arg0>0x2c */
struct CollectRenderNode_2C {
    u8 pad_0[0x28];
    CollectRenderNode_2C_28 * unk_28; /* 0x28 */
    CollectRenderNode_2C_2C * unk_2C; /* 0x2c */
    s32 unk_30; /* 0x30 */
};
typedef char dbz_size_check_CollectRenderNode_2C[1 - 2 * (sizeof(CollectRenderNode_2C) != 0x34)];

/* 0x34 bytes; used by 1 functions; e.g. arg:0022D0E0:arg0>0x2c>0x28 */
struct CollectRenderNode_2C_28 {
    u8 pad_0[0x28];
    s32 unk_28; /* 0x28 */
    s32 unk_2C; /* 0x2c */
    s32 unk_30; /* 0x30 */
};
typedef char dbz_size_check_CollectRenderNode_2C_28[1 - 2 * (sizeof(CollectRenderNode_2C_28) != 0x34)];

/* 0x34 bytes; used by 1 functions; e.g. arg:0022D0E0:arg0>0x2c>0x2c */
struct CollectRenderNode_2C_2C {
    u8 pad_0[0x28];
    s32 unk_28; /* 0x28 */
    s32 unk_2C; /* 0x2c */
    s32 unk_30; /* 0x30 */
};
typedef char dbz_size_check_CollectRenderNode_2C_2C[1 - 2 * (sizeof(CollectRenderNode_2C_2C) != 0x34)];


M2C_UNK enqueue_render_graph_record();
M2C_UNK func_22D0E0();
M2C_UNK memcpy_00125740();
M2C_UNK remove_render_queue_record();
extern s32 D_004706AC;
extern s32 D_004706B4;
extern s32 D_004706B8;
extern s32 D_004706BC;
extern s32 *D_004706C0;
extern s32 D_004706E0;
extern s32 D_004706E8;
extern s32 D_004706EC;

void collect_render_node_graph(CollectRenderNode *arg0, s32 arg1)
{
  unsigned int new_var;
  CollectRenderNode_28 *temp_s2;
  CollectRenderNode_28_28 *temp_s1;
  CollectRenderNode_28_2C *temp_s1_2;
  CollectRenderNode_2C *temp_s2_2;
  CollectRenderNode_2C_28 *temp_s1_3;
  CollectRenderNode_2C_2C *temp_s1_4;
  u8 *var_a1;
  s32 temp_a0;
  s32 temp_a0_10;
  s32 temp_a0_11;
  s32 temp_a0_12;
  s32 temp_a0_13;
  s32 temp_a0_14;
  s32 temp_a0_15;
  s32 temp_a0_16;
  s32 temp_a0_17;
  s32 temp_a0_18;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 temp_a0_6;
  s32 temp_a0_7;
  s32 temp_a0_8;
  s32 temp_a0_9;
  s32 temp_a1;
  s32 temp_a1_2;
  unsigned int temp_a2;
  s32 var_a3;
  temp_s2 = arg0->unk_28;
  if (temp_s2 != ((void *) 0))
  {
    temp_s1 = temp_s2->unk_28;
    if (temp_s1 != ((void *) 0))
    {
      temp_a0 = temp_s1->unk_28;
      if (temp_a0 != 0)
      {
        func_22D0E0(temp_a0);
      }
      enqueue_render_graph_record(temp_s1->unk_30, arg1);
      *((s32 *) (D_004706E0 + (D_004706E8 * 4))) = (int) temp_s1;
      temp_a0_2 = D_004706E8 + 1;
      D_004706E8 = temp_a0_2;
      if (temp_a0_2 == D_004706EC)
      {
        D_004706E8 = 0;
      }
      temp_a0_3 = temp_s1->unk_2C;
      if (temp_a0_3 != 0)
      {
        func_22D0E0(temp_a0_3, arg1);
      }
    }
    temp_a0_4 = temp_s2->unk_30;
    *((s32 *) (D_004706AC + (D_004706B4 * 4))) = temp_a0_4;
    temp_a1 = D_004706B4 + 1;
    D_004706B4 = temp_a1;
    if (temp_a1 == D_004706B8)
    {
      D_004706B4 = 0;
    }
    if (arg1 != 0)
    {
      remove_render_queue_record(temp_a0_4, temp_a1);
    }
    *((s32 *) (D_004706E0 + (D_004706E8 * 4))) = (int) temp_s2;
    temp_a0_5 = D_004706E8 + 1;
    D_004706E8 = temp_a0_5;
    if (temp_a0_5 == D_004706EC)
    {
      D_004706E8 = 0;
    }
    temp_s1_2 = temp_s2->unk_2C;
    if (temp_s1_2 != ((void *) 0))
    {
      temp_a0_6 = temp_s1_2->unk_28;
      if (temp_a0_6 != 0)
      {
        func_22D0E0(temp_a0_6, arg1);
      }
      enqueue_render_graph_record(temp_s1_2->unk_30, arg1);
      *((s32 *) (D_004706E0 + (D_004706E8 * 4))) = (int) temp_s1_2;
      temp_a0_7 = D_004706E8 + 1;
      D_004706E8 = temp_a0_7;
      if (temp_a0_7 == D_004706EC)
      {
        D_004706E8 = 0;
      }
      temp_a0_8 = temp_s1_2->unk_2C;
      if (temp_a0_8 != 0)
      {
        func_22D0E0(temp_a0_8, arg1);
      }
    }
  }
  temp_a2 = arg0->unk_30;
  new_var = temp_a2;
  *((s32 *) (D_004706AC + (D_004706B4 * 4))) = new_var;
  temp_a0_9 = D_004706B4 + 1;
  D_004706B4 = temp_a0_9;
  if (temp_a0_9 == D_004706B8)
  {
    D_004706B4 = 0;
  }
  if (arg1 != 0)
  {
    var_a3 = 0;
    if (0 < D_004706BC)
    {
      var_a1 = (u8 *) D_004706C0;
      loop_26:
      if ((*((s32 *) var_a1)) == new_var)
      {
        memcpy_00125740(((u8 *) D_004706C0) + (var_a3 * 8), ((u8 *) D_004706C0) + ((var_a3 + 1) * 8), (D_004706BC - var_a3) * 8, var_a3);
        D_004706BC -= 1;
      }
      else
      {
        var_a3 += 1;
        var_a1 += 8;
        if (var_a3 < D_004706BC)
        {
          goto loop_26;
        }
      }

    }
  }
  *((s32 *) (D_004706E0 + (D_004706E8 * 4))) = (int) arg0;
  temp_a0_10 = D_004706E8 + 1;
  D_004706E8 = temp_a0_10;
  if (temp_a0_10 == D_004706EC)
  {
    D_004706E8 = 0;
  }
  temp_s2_2 = arg0->unk_2C;
  if (temp_s2_2 != ((void *) 0))
  {
    temp_s1_3 = temp_s2_2->unk_28;
    if (temp_s1_3 != ((void *) 0))
    {
      temp_a0_11 = temp_s1_3->unk_28;
      if (temp_a0_11 != 0)
      {
        func_22D0E0(temp_a0_11, arg1);
      }
      enqueue_render_graph_record(temp_s1_3->unk_30, arg1);
      *((s32 *) (D_004706E0 + (D_004706E8 * 4))) = (int) temp_s1_3;
      temp_a0_12 = D_004706E8 + 1;
      D_004706E8 = temp_a0_12;
      if (temp_a0_12 == D_004706EC)
      {
        D_004706E8 = 0;
      }
      temp_a0_13 = temp_s1_3->unk_2C;
      if (temp_a0_13 != 0)
      {
        func_22D0E0(temp_a0_13, arg1);
      }
    }
    temp_a0_14 = temp_s2_2->unk_30;
    *((s32 *) (D_004706AC + (D_004706B4 * 4))) = temp_a0_14;
    temp_a1_2 = D_004706B4 + 1;
    D_004706B4 = temp_a1_2;
    if (temp_a1_2 == D_004706B8)
    {
      D_004706B4 = 0;
    }
    if (arg1 != 0)
    {
      remove_render_queue_record(temp_a0_14, temp_a1_2);
    }
    *((s32 *) (D_004706E0 + (D_004706E8 * 4))) = (int) temp_s2_2;
    temp_a0_15 = D_004706E8 + 1;
    D_004706E8 = temp_a0_15;
    if (temp_a0_15 == D_004706EC)
    {
      D_004706E8 = 0;
    }
    temp_s1_4 = temp_s2_2->unk_2C;
    if (temp_s1_4 != ((void *) 0))
    {
      temp_a0_16 = temp_s1_4->unk_28;
      if (temp_a0_16 != 0)
      {
        func_22D0E0(temp_a0_16, arg1);
      }
      enqueue_render_graph_record(temp_s1_4->unk_30, arg1);
      *((s32 *) (D_004706E0 + (D_004706E8 * 4))) = (int) temp_s1_4;
      temp_a0_17 = D_004706E8 + 1;
      D_004706E8 = temp_a0_17;
      if (temp_a0_17 == D_004706EC)
      {
        D_004706E8 = 0;
      }
      temp_a0_18 = temp_s1_4->unk_2C;
      if (temp_a0_18 != 0)
      {
        func_22D0E0(temp_a0_18, arg1);
      }
    }
  }
}


