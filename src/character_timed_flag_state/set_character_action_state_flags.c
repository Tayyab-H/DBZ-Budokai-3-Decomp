#include "m2c_prelude.h"

void set_character_action_state_flags(void *arg0, s32 arg1)
{
  int new_var;
  new_var = (new_var = arg1 & 0xFF00) & (0xFFFF & 0xFFFFFFFFu);
  *((u16 *) (((s8 *) arg0) + 0xCB2)) = (u16) ((*((u16 *) (((s8 *) arg0) + 0xCB2))) | new_var);
}


