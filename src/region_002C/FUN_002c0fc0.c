#include "m2c_prelude.h"

s32 acquire_render_record_node(s32, float);
M2C_UNK collect_render_node_graph();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

void FUN_002c0fc0(u8 *arg0)
{
  s32 var_s2;
  s8 *new_var;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 temp_a0_5;
  s32 var_s1;
  u8 *var_s0;
  s32 *new_var2;
  s32 *p;
  s32 *p2;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 4));
  D_00470704 = temp_a0;
  D_0047070C = 0x2000;
  D_00470708 = 0;
  set_resource_translation_context(temp_a0, 0x2000);
  D_00470238 = 0;
  temp_a0_2 = *((s32 *) (((s8 *) arg0) + 0xC));
  if (temp_a0_2 != 0)
  {
    collect_render_node_graph(temp_a0_2, 1);
  }
  new_var = (s8 *) arg0;
  p = (s32 *) *((s32 *) arg0);
  p2 = (s32 *) (p[7]);
  *((s32 *) (new_var + 0xC)) = acquire_render_record_node(p2[58], 0);
  temp_a0_3 = *((s32 *) (new_var + 0x10));
  if (temp_a0_3 != 0)
  {
    collect_render_node_graph(temp_a0_3, 1);
  }
  p = (s32 *) *((s32 *) arg0);
  p2 = (s32 *) (p[7]);
  *((s32 *) (new_var + 0x10)) = acquire_render_record_node(p2[60], 0);
  temp_a0_4 = *((s32 *) (new_var + 0x2C));
  if (temp_a0_4 != 0)
  {
    collect_render_node_graph(temp_a0_4, 1);
  }
  p = (s32 *) *((s32 *) arg0);
  p2 = (s32 *) (p[7]);
  *((s32 *) (new_var + 0x2C)) = acquire_render_record_node(p2[56], 0);
  temp_a0_5 = *((s32 *) (new_var + 0x14));
  if (temp_a0_5 != 0)
  {
    collect_render_node_graph(temp_a0_5, 1);
  }
  p = (s32 *) *((s32 *) arg0);
  p2 = (s32 *) (p[7]);
  *((s32 *) (new_var + 0x14)) = acquire_render_record_node(p2[82], 0);
  var_s2 = 0;
  var_s1 = 0;
  var_s0 = arg0;
  do
  {
    if (var_s2 < ((s32) (*((u8 *) (new_var + 0xAC)))))
    {
      p = (s32 *) *((s32 *) arg0);
      p2 = (s32 *) (p[7]);
      *((s32 *) (((s8 *) var_s0) + 0x3C)) = acquire_render_record_node(*((s32 *) (((s8 *) p2) + var_s1 + 0x128)), 0);
      p = (s32 *) *((s32 *) arg0);
      p2 = (s32 *) (p[7]);
      *((s32 *) (((s8 *) var_s0) + 0x40)) = acquire_render_record_node(*((s32 *) (((s8 *) p2) + var_s1 + 0x100)), 0);
    }
    else
    {
      *((s32 *) (((s8 *) var_s0) + 0x3C)) = 0;
      *((s32 *) (((s8 *) var_s0) + 0x40)) = 0;
    }
    var_s2 += 1;
    *((s32 *) (((s8 *) var_s0) + 0x44)) = 0;
    var_s1 += 4;
    var_s0 += 0xC;
  }
  while (var_s2 < 8);
}
