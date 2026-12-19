#include "m2c_prelude.h"

M2C_UNK enqueue_render_graph_record();
M2C_UNK retire_tcb_record();
extern M2C_UNK D_0058BF30[];

void FUN_00239f60(u8 *arg0)
{
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a0_3;
  s32 temp_a1;
  s8 *new_var;
  s32 var_s0;
  new_var = ((u8 *) arg0) + 0x30;
  temp_a1 = temp_a1 * 4;
  temp_a1 = *((s32 *) (((s8 *) arg0) + 0x34));
  *((&(*D_0058BF30)) + temp_a1) = 0;
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x50));
  if (temp_a0 != 0)
  {
    retire_tcb_record(temp_a0, temp_a1 * 4);
  }
  temp_a0_2 = *((s32 *) (((s8 *) new_var) + 0x1c));
  if (temp_a0_2 != 0)
  {
    enqueue_render_graph_record(temp_a0_2, 1);
    new_var = (s8 *) new_var;
    *((s32 *) (new_var + 0x1c)) = 0;
  }
  var_s0 = 0;
  do
  {
    temp_a0_3 = *((s32 *) (new_var + 0xC));
    if (temp_a0_3 != 0)
    {
      enqueue_render_graph_record(temp_a0_3, 1);
    }
    var_s0 += 1;
    *((s32 *) (new_var + 0xC)) = 0;
    new_var += 4;
  }
  while (((var_s0 - 1) + 1) < ((4 - 1) + 1));
}



