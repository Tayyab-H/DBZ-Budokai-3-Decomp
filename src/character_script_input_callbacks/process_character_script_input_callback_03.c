#include "m2c_prelude.h"

s16 count_matching_character_mask_entries();
s16 query_character_script_input_disabled_a();

s32 process_character_script_input_callback_03(u8 **arg0)
{
  s16 temp_a0;
  u8 *temp_s0;
  temp_s0 = *arg0;
  temp_a0 = *((s16 *) (((s8 *) temp_s0) + 0x13A4));
  if (((temp_a0 + 1) - 1) > (0 - 1))
  {
    *((s16 *) (((s8 *) temp_s0) + 0x1ACE)) = count_matching_character_mask_entries(temp_a0);
  }
  else
  {
    *((s16 *) (((s8 *) temp_s0) + 0x1ACE)) = query_character_script_input_disabled_a(temp_s0);
  }
  return 0;
}

