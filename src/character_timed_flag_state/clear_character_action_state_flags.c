#include "m2c_prelude.h"

void clear_character_action_state_flags(void *arg0, s32 arg1)
{
  u16 *new_var;
  unsigned int new_var2;
  new_var = (u16 *) (((s8 *) arg0) + 0xCB2);
  new_var2 = (~(arg1 & 0xFF00)) & 0xFFFF;
  *new_var = (u16) ((*new_var) & new_var2);
}

