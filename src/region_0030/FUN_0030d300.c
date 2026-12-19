#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
M2C_UNK FUN_00143f20(s32, s32, f32);
s32 build_render_node_from_source(s32, f32);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
typedef union { s64 value; s16 index[4]; } IndexTable;
extern IndexTable D_004701C8;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470994;
extern f32 D_004E0614[];
typedef struct tcb_record tcb_record;
extern void FUN_0030c870(tcb_record *);

void FUN_0030d300(u8 *arg0)
{
  IndexTable table;
  M2C_UNK *var_v1;
  s32 temp_a0;
  s8 *new_var2;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  u8 *temp_s0;
  s8 *new_var3;
  s8 *new_var;
  u8 *temp_s1;
  temp_s1 = *((u8 **) (((s8 *) arg0) + 0x30));
  FUN_00143f20(0, 0, *D_004E0614);
  if (!((*D_004E0614) <= 0.0f))
  {
    FUN_00143d60(0, 0, 0x16, 0);
  }
  temp_s0 = D_00470994;
  temp_a0 = *((s32 *) (((s8 *) temp_s0) + 0xC));
  D_00470704 = temp_a0;
  D_0047070C = 0x4000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x4000);
  D_00470238 = 0;
  table = D_004701C8;
  temp_a0_2 = *((s32 *) ((new_var3 = (s8 *) temp_s1) + 0x5C));
  if (temp_a0_2 != 0)
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  *((s32 *) (new_var3 + 0x5C)) = build_render_node_from_source(*((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 8)))) + 0x14))) + (table.index[*((s8 *) (new_var3 + 0xB))] * 4))), 0);
  temp_a0_3 = *((s32 *) (new_var3 + 0x60));
  if (temp_a0_3 != 0)
  {
    collect_render_node_graph(temp_a0_3, 1);
  }
  *((s32 *) (new_var3 + 0x60)) = build_render_node_from_source(*((s32 *) ((*((s32 *) (((s8 *) (*((u8 **) ((new_var2 = (s8 *) temp_s0) + 8)))) + 0x14))) + (table.index[2 + *((s8 *) (new_var3 + 0xB))] * 4))), 0);
  new_var = new_var3;
  temp_a0_4 = *((s32 *) (new_var + 0x64));
  if (temp_a0_4 != 0)
  {
    collect_render_node_graph(temp_a0_4, 1);
    *((s32 *) (new_var3 + 0x64)) = 0;
  }
  *((s32 *) (new_var3 + 0x1C)) = 0x42700000;
  *((s16 *) (new_var3 + 0)) = 6;
  *((s16 *) (new_var + 4)) = 4;
  var_v1 = (&FUN_0030c870 == 0) ? (void *) 0 : (void *) &FUN_0030c870;
  *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
}


