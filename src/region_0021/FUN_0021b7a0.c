#include "m2c_prelude.h"

M2C_UNK collect_and_render_records_for_node();
extern void *D_00470570;

void FUN_0021b7a0(void *arg0)
{
  s32 temp_a0;
  s8 *new_var;
  s32 temp_a0_2;
  s8 temp_a1;
  temp_a1 = *((s8 *) (((s8 *) D_00470570) + 0x8975));
  if (temp_a1 != 1)
  {
    new_var = (new_var = (s8 *) arg0) + 0x30;
    temp_a0 = *((s32 *) new_var);
    if (temp_a0 != 0)
    {
      collect_and_render_records_for_node(temp_a0, temp_a1);
    }
    temp_a0_2 = *((s32 *) (new_var + 4));
    if (temp_a0_2 != 0)
    {
      collect_and_render_records_for_node(temp_a0_2);
    }
  }
}

