#include "m2c_prelude.h"

s32 character_render_slot_status();
extern s32 D_00470570;

u32 poll_character_render_slot_callback(void *arg0)
{
  unsigned int new_var;
  new_var = (*((s8 *) (((s8 *) arg0) + 0x28))) * 4;
  if (character_render_slot_status(*((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934)), *((s8 *) (((s8 *) arg0) + 0x29))) != 0)
  {
    *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
    return 1;
  }
  new_var = 3;
  if (arg0)
  {
    return new_var;
  }
  else
  {
    return 3;
  }
}



