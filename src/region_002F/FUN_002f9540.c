#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void FUN_002f9540(void *arg0)
{
  void *new_var4;
  void *new_var;
  u8 *new_var3;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 var_s1;
  u8 *temp_s2;
  s8 *new_var2;
  void *temp_s3;
  u8 *var_s0;
  var_s1 = 0;
  new_var4 = *((void **) (((s8 *) arg0) + 0x30));
  temp_s3 = new_var4;
  var_s0 = temp_s3;
  do
  {
    temp_a0 = *((s32 *) (((s8 *) var_s0) + 0x3C));
    new_var3 = var_s0 + 0x38;
    temp_s2 = new_var3;
    if (temp_a0 != 0)
    {
      collect_render_node_graph(temp_a0, 1);
      *((s32 *) (((s8 *) temp_s2) + 4)) = 0;
    }
    new_var2 = (s8 *) temp_s2;
    temp_a0_2 = *((s32 *) (new_var2 + 8));
    if (temp_a0_2 != 0)
    {
      collect_render_node_graph(temp_a0_2, 1);
      *((s32 *) (new_var2 + 8)) = 0;
    }
    var_s1 += 1;
    var_s0 += 0x1C;
  }
  while (var_s1 < 0x27);
  release_pool_block(temp_s3);
  retire_tcb_record(arg0);
}





