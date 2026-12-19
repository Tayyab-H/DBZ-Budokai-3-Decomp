#include "m2c_prelude.h"

s32 FUN_0022bf80();
M2C_UNK FUN_00291bf0();
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_record();
extern M2C_UNK D_005AA550[];
extern s32 D_005AA5E4[];
extern void FUN_00295300(void);

void advance_hyper_control_task_when_ready(u8 *arg0)
{
  M2C_UNK *var_v1;
  s32 temp_a0;
  s32 temp_a0_2;
  M2C_UNK **new_var;
  M2C_UNK **new_var2;
  int var_s1;
  s8 *var_s0;
  new_var2 = (M2C_UNK **) arg0;
  FUN_00291bf0();
  if (FUN_0022bf80(*D_005AA5E4) == 0xFF)
  {
    var_s1 = 0;
    var_s0 = ((s8 *) var_s0) + 0x94;
    var_s0 = &(*D_005AA550);
    new_var = new_var2;
    do
    {
      temp_a0 = *((s32 *) (((s8 *) var_s0) + 0x94));
      if (temp_a0 != 0)
      {
        collect_render_node_graph(temp_a0, 1);
        ((s32 *) (((s8 *) var_s0) + 0x90))[1] = 0;
      }
      temp_a0_2 = *((s32 *) (((s8 *) var_s0) + 0x5C));
      if (temp_a0_2 != 0)
      {
        retire_tcb_record(temp_a0_2);
        *((s32 *) (var_s0 + 0x5C)) = 0;
      }
      var_s1 += 1;
      var_s0 += 4;
    }
    while (var_s1 < 5);
    if ((void *) &FUN_00295300 == (void *) 0)
    {
      var_v1 = (void *) 0;
    }
    else
    {
      var_v1 = (void *) &FUN_00295300;
    }
    *(M2C_UNK **) (((s8 *) new_var2) + 0x1C) = var_v1;
  }
}


