#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();

void FUN_00259b70(void *arg0)
{
  s8 *new_var;
  s32 temp_a0;
  new_var = (s8 *) (((u8 *) arg0) + 0x30);
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x34));
  if (temp_a0 != 0)
  {
    collect_render_node_graph(temp_a0, 1);
  }
  *((s32 *) (new_var + 4)) = 0;
}

