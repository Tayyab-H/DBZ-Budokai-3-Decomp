#include "character_animation_state.h"
#include "render_data_context.h"

#include <stdint.h>

void clear_character_action_state_flags(void *character_state,
                                        uint32_t requested_flags);

void update_character_timed_flag_state(void *character_state)
{
  uint8_t *state = (uint8_t *) character_state;
  float step;
  float remaining;
  uint8_t *base = (uint8_t *) g_render_data_base;
  if (*(int8_t *)(state + 0x2011u) != 0)
  {
    step = *(const float *)(base + 0x88F0u);
    *(float *)(state + 0x185Cu) -= step;
    remaining = *(float *)(state + 0x185Cu);
    if (remaining <= 0.0f)
    {
      state[0x2011u] = 0;
      *(float *)(state + 0x185Cu) = 0.0f;
      clear_character_action_state_flags(character_state, 0x4000u);
    }
  }
}
