#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();

void FUN_00285c10(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_a0_10;
  s32 *new_var;
  s32 temp_a0_11;
  s32 temp_a0_12;
  s32 temp_a0_13;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 temp_a0_6;
  s32 temp_a0_7;
  s32 temp_a0_8;
  s32 temp_a0_9;
  s32 var_s0;
  u8 *var_s2;
  var_s2 = arg0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x14));
  if (temp_a0 != 0)
  {
    collect_render_node_graph(temp_a0, 1);
  }
  temp_a0_2 = *((s32 *) (((s8 *) var_s2) + 0x18));
  if (temp_a0_2 != 0)
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  temp_a0_3 = *((s32 *) (((s8 *) var_s2) + 0x1C));
  if (temp_a0_3 != 0)
  {
    collect_render_node_graph(temp_a0_3, 1);
  }
  temp_a0_4 = *((s32 *) (((s8 *) var_s2) + 0x20));
  if (temp_a0_4 != 0)
  {
    collect_render_node_graph(temp_a0_4, 1);
  }
  temp_a0_5 = *((s32 *) (((s8 *) var_s2) + 0x24));
  if (temp_a0_5 != 0)
  {
    collect_render_node_graph(temp_a0_5, 1);
  }
  temp_a0_6 = *((s32 *) (((s8 *) var_s2) + 0x28));
  if (temp_a0_6 != 0)
  {
    collect_render_node_graph(temp_a0_6, 1);
  }
  temp_a0_7 = *((s32 *) (((s8 *) var_s2) + 0x2C));
  if (temp_a0_7 != 0)
  {
    collect_render_node_graph(temp_a0_7, 1);
  }
  temp_a0_8 = *((s32 *) (((s8 *) var_s2) + 0x30));
  if (temp_a0_8 != 0)
  {
    collect_render_node_graph(temp_a0_8, 1);
  }
  temp_a0_9 = *((s32 *) (((s8 *) var_s2) + 0x34));
  if (temp_a0_9 != 0)
  {
    collect_render_node_graph(temp_a0_9, 1);
  }
  temp_a0_10 = *((s32 *) (((s8 *) var_s2) + 0x38));
  if (temp_a0_10 != 0)
  {
    collect_render_node_graph(temp_a0_10, 1);
  }
  temp_a0_11 = *((s32 *) (((s8 *) var_s2) + 0x3C));
  if (temp_a0_11 != 0)
  {
    collect_render_node_graph(temp_a0_11, 1);
  }
  temp_a0_12 = *((s32 *) (((s8 *) var_s2) + 0x40));
  if (temp_a0_12 != 0)
  {
    collect_render_node_graph(temp_a0_12, 1);
  }
  var_s0 = 0;
  do
  {
    new_var = (s32 *) (((s8 *) var_s2) + 0x44);
    temp_a0_13 = *new_var;
    if (temp_a0_13 != 0)
    {
      collect_render_node_graph(temp_a0_13, 1);
      *new_var = 0;
    }
    var_s0 += 1;
    var_s2 += 0xC;
  }
  while (var_s0 < 0xD);
}

