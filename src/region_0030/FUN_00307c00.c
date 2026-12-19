#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();

void FUN_00307c00(void **arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s8 *new_var;
  s32 temp_a0_5;
  s32 var_s2;
  s32 var_s2_2;
  u8 *var_s1;
  u8 *var_s1_2;
  new_var = *arg0;
  temp_a0 = *((s32 *) (((s8 *) new_var) + 0x58));
  if (temp_a0 != 0)
  {
    collect_render_node_graph(temp_a0, 1);
  }
  new_var = (s8 *) new_var;
  temp_a0_2 = *((s32 *) (new_var + 0x5C));
  if (temp_a0_2 != 0)
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  var_s2 = 0;
  var_s1 = new_var;
  do
  {
    temp_a0_3 = *((s32 *) (((s8 *) var_s1) + 0x60));
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 1);
    }
    var_s2 += 1;
    var_s1 += 4;
  }
  while (var_s2 < 2);
  var_s2_2 = 0;
  var_s1_2 = new_var;
  do
  {
    temp_a0_4 = *((s32 *) (((s8 *) var_s1_2) + 0x68));
    if (temp_a0_4 != 0)
    {
      collect_render_node_graph(temp_a0_4, 1);
    }
    var_s2_2 += 1;
    var_s1_2 += 4;
  }
  while (var_s2_2 < 2);
  temp_a0_4 = 0;
  do
  {
    temp_a0_5 = *((s32 *) (new_var + 0x70));
    if (temp_a0_5 != 0)
    {
      collect_render_node_graph(temp_a0_5, 1);
    }
    new_var--;
    temp_a0_4 += 1;
    new_var += 4;
    new_var++;
  }
  while (temp_a0_4 < 7);
}





