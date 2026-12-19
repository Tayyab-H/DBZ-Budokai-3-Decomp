#include "m2c_prelude.h"

s16 query_character_script_input_low_mask();
s16 query_character_script_input_mask();

s32 process_character_script_input_callback_01(u8 *arg0)
{
  s8 *new_var;
  u8 *temp_s0;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0));
  new_var = (s8 *) temp_s0;
  if ((*((s16 *) (new_var + 0x13A4))) > (0 - 1))
  {
    *((s16 *) (((s8 *) temp_s0) + 0x1ACE)) = query_character_script_input_mask(temp_s0 + 0x1360, *((s16 *) (((s8 *) arg0) + 8)));
    if ((*((s16 *) (new_var + 0x1ACE))) != 0)
    {
      return 1;
    }
    goto block_6;
  }
  *((s16 *) (((s8 *) temp_s0) + 0x1ACE)) = query_character_script_input_low_mask(temp_s0);
  if ((*((s16 *) (new_var + 0x1ACE))) != 0)
  {
    return 1;
  }
  block_6:
  return 0;

}


