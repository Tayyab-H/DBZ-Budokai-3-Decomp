#include "m2c_prelude.h"
typedef struct Obj_002B5A40_a0 Obj_002B5A40_a0;
typedef struct Obj_002B5A40_a0_30 Obj_002B5A40_a0_30;

/* 0x34 bytes; used by 1 functions; e.g. arg:002B5A40:arg0 */
struct Obj_002B5A40_a0 {
    u8 pad_0[0x30];
    Obj_002B5A40_a0_30 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_Obj_002B5A40_a0[1 - 2 * (sizeof(Obj_002B5A40_a0) != 0x34)];

/* 0x18 bytes; used by 1 functions; e.g. arg:002B5A40:arg0>0x30 */
struct Obj_002B5A40_a0_30 {
    u8 pad_0[0x8];
    f32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s32 unk_14; /* 0x14 */
};
typedef char dbz_size_check_Obj_002B5A40_a0_30[1 - 2 * (sizeof(Obj_002B5A40_a0_30) != 0x18)];


s32 FUN_0022bf80();
M2C_UNK FUN_002b5460();
M2C_UNK FUN_002b58a0();
M2C_UNK collect_render_node_graph();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern u8 *D_00470908;

void FUN_002b5a40(Obj_002B5A40_a0 *arg0)
{
  s8 *new_var;
  Obj_002B5A40_a0_30 *temp_s0;
  f32 temp_f1;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  u8 *temp_s1;
  temp_s0 = arg0->unk_30;
  temp_s1 = D_00470908;
  FUN_002b58a0(temp_s0);
  FUN_002b5460();
  temp_f1 = temp_s0->unk_8 - 0.2f;
  temp_s0->unk_8 = temp_f1;
  if (temp_f1 < 0.0f)
  {
    temp_s0->unk_8 = 0.0f;
  }
  if (FUN_0022bf80(temp_s0->unk_C) == 0xFF)
  {
    temp_a0 = temp_s0->unk_C;
    if (temp_a0 != 0)
    {
      collect_render_node_graph(temp_a0, 1);
    }
    temp_a0_2 = temp_s0->unk_10;
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
    }
    temp_a0_3 = temp_s0->unk_14;
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 1);
    }
    release_pool_block(temp_s0);
    retire_tcb_record(*((s32 *) (((s8 *) temp_s1) + 0)));
    new_var = (s8 *) temp_s1;
    retire_tcb_record(*((s32 *) (new_var + 4)));
    *((s32 *) (new_var + 0)) = 0;
    *((s32 *) (new_var + 4)) = 0;
  }
}

