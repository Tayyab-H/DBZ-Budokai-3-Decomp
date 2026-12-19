#include "m2c_prelude.h"
#include "character_animation_state.h"

M2C_UNK register_character_meta_control_transition();

extern u8 *D_00470570;

void update_character_meta_control_target(void *character_state)
{
  u8 *arg0 = character_state;
  s8 *new_var;
  s32 temp_v0;
  if ((*((s16 *) (((s8 *) D_00470570) + 0x8944))) == 0)
  {
    temp_v0 = select_character_meta_control_target_index(character_state);
    if (((*((s32 *) (((s8 *) arg0) + 0xBA4))) != temp_v0) && ((*((s32 *) (((s8 *) arg0) + 0xBA8))) != temp_v0))
    {
      new_var = (s8 *) arg0;
      if ((*((s8 *) (new_var + 0x200F))) == 2)
      {
        *((s32 *) (new_var + 0x1A48)) = -1;
        *((s8 *) (new_var + 0x200F)) = 0;
      }
      register_character_meta_control_transition(arg0 + 0x650, temp_v0);
    }
  }
}


