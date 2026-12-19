#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_record();
extern s32 D_0058D4F0[];

void FUN_00256f80(u8 *arg0)
{
  u8 **new_var5;
  s8 *new_var4;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s8 *new_var3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 temp_a0_6;
  s32 temp_a0_7;
  u8 *temp_s2;
  s8 *new_var;
  u8 *temp_v0;
  u8 *var_s0;
  s8 *new_var2;
  new_var3 = (s8 *) arg0;
  temp_v0 = *(new_var5 = (u8 **) (new_var3 + 0x30));
  temp_a0 = *((s32 *) (((s8 *) temp_v0) + 0x34));
  temp_s2 = ((u8 *) temp_v0) + 0x30;
  if (temp_a0 != 0)
  {
    collect_render_node_graph(*((s32 *) (((s8 *) temp_v0) + 0x34)), 1);
  }
  new_var4 = (s8 *) temp_s2;
  *((s32 *) (((s8 *) temp_s2) + 4)) = 0;
  new_var2 = (s8 *) temp_s2;
  temp_a0 = 0;
  var_s0 = temp_s2;
  do
  {
    temp_a0_2 = *((s32 *) (((s8 *) var_s0) + 0xC));
    new_var = (s8 *) var_s0;
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
    }
    *((s32 *) (new_var + 0xC)) = 0;
    temp_a0_3 = *((s32 *) (new_var + 0x14));
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 1);
    }
    *((s32 *) (((s8 *) var_s0) + 0x14)) = 0;
    temp_a0_4 = *((s32 *) (new_var + 0x1C));
    if (temp_a0_4 != 0)
    {
      collect_render_node_graph(temp_a0_4, 1);
    }
    *((s32 *) (new_var + 0x1C)) = 0;
    temp_a0_5 = *((s32 *) (new_var + 0x24));
    if (temp_a0_5 != 0)
    {
      collect_render_node_graph(temp_a0_5, 1);
    }
    *((s32 *) (((s8 *) var_s0) + 0x24)) = 0;
    temp_a0_6 = *((s32 *) (new_var + 0x2C));
    if (temp_a0_6 != 0)
    {
      collect_render_node_graph(temp_a0_6, 1);
    }
    temp_a0 += 1;
    *((s32 *) (((s8 *) var_s0) + 0x2C)) = 0;
    var_s0 += 4;
  }
  while (temp_a0 < 2);
  var_s0 = temp_s2;
  temp_a0_7 = *((s32 *) (new_var2 + 8));
  new_var2 = new_var4;
  if (temp_a0_7 != 0)
  {
    collect_render_node_graph(temp_a0_7, 1);
  }
  *((s32 *) (new_var2 + 8)) = 0;
  retire_tcb_record(*new_var5);
  *((u8 **) (((s8 *) arg0) + 0x30)) = (u8 *) 0;
  *D_0058D4F0 = 0;
  *D_0058D4F0 = 0;
}









