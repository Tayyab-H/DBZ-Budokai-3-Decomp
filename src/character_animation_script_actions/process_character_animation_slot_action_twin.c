#include "m2c_prelude.h"

M2C_UNK process_character_animation_slot_events_twin();
M2C_UNK refresh_character_animation_binding_if_ready();
extern s32 D_00470570;

s32 process_character_animation_slot_action_twin(void *arg0, void *arg1)
{
  s32 temp_s0;
  int new_var;
  void *temp_a0;
  temp_a0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_a0) + 4))) * 4;
  temp_s0 = *((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934));
  process_character_animation_slot_events_twin(temp_s0, *((s32 *) (((s8 *) temp_a0) + 0)));
  refresh_character_animation_binding_if_ready(temp_s0);
  return 1;
}

