#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK destroy_sofdec_playback_slot();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern u8 *D_004708BC;

void FUN_0029ccc0(void)
{
  s16 temp_a0;
  long temp_a0_2;
  unsigned long new_var;
  volatile unsigned int new_var2;
  s32 temp_a0_3;
  s32 temp_a0_4;
  s32 var_s0;
  s32 var_s0_2;
  s32 var_s1;
  var_s1 = 2;
  retire_tcb_records_by_masks(var_s1, 0x10000, 0);
  var_s1 = (var_s0 = 0);
  do
  {
    if ((*((s32 *) (D_004708BC + var_s1))) != 0)
    {
      release_file_request(*((s32 *) (D_004708BC + var_s1)), 0);
    }
    temp_a0_2 = *((s32 *) (((s8 *) (D_004708BC + var_s1)) + 8));
    if (temp_a0_2 != 0)
    {
      release_file_work_reference(temp_a0_2);
    }
    var_s0 += 1;
    var_s1 += 4;
  }
  while (var_s0 < 2);
  new_var = (temp_a0_4 = (var_s0_2 = 0));
  do
  {
    temp_a0_3 = *((s32 *) (((s8 *) (D_004708BC + temp_a0_4)) + 0x6C));
    if (temp_a0_3 != 0)
    {
      collect_render_node_graph(temp_a0_3, 1);
    }
    var_s0_2 += 1;
    temp_a0_4 += 4;
  }
  while (var_s0_2 < 0x10);
  temp_a0_4 = *((s32 *) (((s8 *) D_004708BC) + 0xD0));
  if (temp_a0_4 >= 0)
  {
    destroy_sofdec_playback_slot(temp_a0_4);
  }
  release_pool_block(D_004708BC);
  D_004708BC = (void *) 0;
}






