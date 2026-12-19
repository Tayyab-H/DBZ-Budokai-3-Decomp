#include "m2c_prelude.h"

extern void *D_00470570;

volatile int passes_character_render_state_gate(void *arg0)
{
  s32 var_v0;
  if (D_00470570 != ((void *) 0))
  {
    var_v0 = (*((s32 *) (((s8 *) D_00470570) + 0x8AA8))) & 2;
  }
  else
  {
    var_v0 = 0;
  }
  if (var_v0 != 0)
  {
    return 0;
  }
  if ((*((s8 *) (((s8 *) arg0) + 0x1FCB))) > 0)
  {
    return 0;
  }
  if (*((s8 *) (((s8 *) arg0) + 0x2010)))
  {
    return 0;
  }
  return 1;
}



