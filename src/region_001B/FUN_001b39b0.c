#include "m2c_prelude.h"

M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
M2C_UNK reset_character_animation_word_queue();
extern M2C_UNK (*D_0046850C[])(void *);

void FUN_001b39b0(void *arg0)
{
  advance_character_frame_state_with_unit_scale(arg0, 0);
  if ((*((s32 *) (((s8 *) arg0) + 0xC64))) != 0)
  {
    reset_character_animation_word_queue(arg0);
    *((s16 *) (((s8 *) arg0) + 0xCB4)) = 0;
    *((s8 *) (((s8 *) arg0) + 0x2004)) = 1;
    *((s8 *) (((s8 *) arg0) + 0x1FFB)) = 1;
    *((s16 *) (((s8 *) arg0) + 0xCB6)) = 0;
    *((s8 *) (((s8 *) arg0) + 0x2006)) = 0;
    D_0046850C[0](arg0);
    record_character_animation_status_event(1, arg0);
  }
}



