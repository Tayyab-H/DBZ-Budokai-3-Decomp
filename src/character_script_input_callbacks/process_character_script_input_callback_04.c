#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of process_character_script_input_callback_04 (.L001D51D8). */

s16 query_character_script_input_mask();
s16 query_character_script_input_mask_with_mode_override();

s32 process_character_script_input_callback_04(u8 *arg0)
{
  s8 *new_var;
  new_var = *((u8 **) (((s8 *) arg0) + 0));
  if ((*((s16 *) (((s8 *) new_var) + 0x13A4))) > (0 - 1))
  {
    new_var = (s8 *) new_var;
    *((s16 *) (new_var + 0x1ACE)) = query_character_script_input_mask(new_var + 0x1360, *((s16 *) (((s8 *) arg0) + 8)));
    if ((*((s16 *) (((s8 *) new_var) + 0x1ACE))) != 0)
    {
      return 1;
    }
    goto block_7;
  }
  *((s16 *) (new_var + 0x1ACE)) = query_character_script_input_mask_with_mode_override(new_var, *((s16 *) (((s8 *) arg0) + 8)));
  if ((*((s16 *) (((s8 *) new_var) + 0x1ACE))) != 0)
  {
    return 1;
  }
  block_7:
  return 0;

}

