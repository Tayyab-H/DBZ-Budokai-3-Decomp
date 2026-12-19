#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_0029e7f0 (.L0029E860). */

s32 is_character_resource_context_ready();

s32 FUN_0029e7f0(void *arg0)
{
  s8 *new_var;
  if (arg0 == ((void *) 0))
  {
    return 1;
  }
  new_var = (s8 *) arg0;
  if ((*((void **) (new_var + 0x2A0))) == ((void *) 0))
  {
    return 1;
  }
  if ((is_character_resource_context_ready(*((s32 *) (new_var + 0))) != 0) && ((*((s16 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x2A0)))) + 4))) == 3))
  {
    return 1;
    if (arg0)
    {
      return 1;
    }
    else
    {
    }
  }
  if (!arg0)
  {
    return 0;
  }
  else
  {
  }
  return 0;
}



