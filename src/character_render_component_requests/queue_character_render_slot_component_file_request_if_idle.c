#include "m2c_prelude.h"

s32 queue_file_read_by_id();

s32 queue_character_render_slot_component_file_request_if_idle(s32 arg0, s32 arg1)
{
  int temp_a0;
  int var_v0;
  int temp_s0;
  int temp_v1;
  temp_v1 = arg0 + (arg1 * 0x1C);
  temp_s0 = temp_v1 + 0x1DF8;
  var_v0 = 0;
  if (*(int *)(temp_v1 + 0x1E10) != 0)
  {
    return 0;
  }
  if ((*(int *)temp_s0 != 0) || (*(int *)(temp_s0 + 0x14) != 0))
  {
    return 0;
  }
  temp_a0 = *(int *)(*(int *)(arg0 + 0x1CF8) + (arg1 * 4));
  if (temp_a0 != -1)
  {
    var_v0 = queue_file_read_by_id(temp_a0, 0, 1);
    *(int *)(temp_s0 + 0x14) = var_v0;
    *(int *)(arg0 + 0x1EF8) = var_v0;
  }
  return var_v0;
}
