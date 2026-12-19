#include "m2c_prelude.h"

extern u8 *D_00470570;

s32 query_character_script_input_disabled_b(u8 *arg0)
{
  if ((*((s16 *) (((s8 *) D_00470570) + 0x8944))) != 0)
  {
    if ((*((s16 *) (((s8 *) arg0) + 0x1AD0))) != 0)
    {
      goto block_3;
    }
  }
  return 0;
  block_3:
  return 0;

}

