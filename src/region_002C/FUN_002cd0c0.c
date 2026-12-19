#include "m2c_prelude.h"

M2C_UNK FUN_0021c660();
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_record();
extern s32 D_005C2050[];

void FUN_002cd0c0(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_v0;
  u8 *var_s3;
  u8 *var_s2;
  s32 var_s1;
  var_s3 = arg0 + 0x30;
  temp_v0 = *((s32 *) (arg0 + 0x30));
  var_s2 = 0;
  if (temp_v0 != 0)
  {
    var_s2 = ((u8 *) temp_v0) + 0x30;
  }
  FUN_0021c660(*((s32 *) (var_s3 + 0xC)));
  var_s1 = 0;
  if (var_s2 != 0)
  {
    u8 *var_s0;
    var_s0 = var_s2;
    do
    {
      temp_a0 = *((s32 *) (var_s0 + 4));
      if (temp_a0 != 0)
      {
        collect_render_node_graph(temp_a0, 1);
        *((s32 *) (var_s0 + 4)) = 0;
      }
      var_s1 += 1;
      var_s0 += 4;
    }
    while (var_s1 < 3);
    temp_a0_2 = *((s32 *) (var_s2 + 0x10));
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
      *((s32 *) (var_s2 + 0x10)) = 0;
    }
    temp_a0_3 = *((s32 *) (var_s2 + 0x14));
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 1);
      *((s32 *) (var_s2 + 0x14)) = 0;
    }
  }
  temp_a0_4 = *((s32 *) var_s3);
  if (temp_a0_4 != 0)
  {
    retire_tcb_record(temp_a0_4);
  }
  *((s32 *) var_s3) = 0;
  D_005C2050[*((s32 *) (var_s3 + 0xC))] = 0;
}

