#include <stdint.h>

#include "character_animation_state.h"
#include "character_animation_value_delta.h"

extern int32_t FUN_001dfe60(float adjustment, void *character,
                            int32_t selector);

/* Target 0x001D97D0. The field meanings and helper contracts are provisional. */
void apply_character_animation_mode_three_adjustment(void *character)
{
  uint8_t * const state = (uint8_t *) character;
  const void *new_var;
  float selected_value;
  if ((*((const int8_t *) ((const void *) (state + 0x2013u)))) != 3)
  {
    return;
  }
  selected_value = 0.0f;
  if ((*((const float *) ((const void *) (state + 0x1a40u)))) > selected_value)
  {
    selected_value = *((const float *) ((const void *) (state + 0x17d4u)));
  }
  else
  {
    selected_value = *((const float *) ((const void *) (state + 0x17d0u)));
  }
  if (selected_value < 1000.0f)
  {
    if ((*((const float *) ((const void *) (state + 0x1a40u)))) > 0.0f)
    {
      selected_value = *((const float *) ((const void *) (state + 0x17d4u)));
    }
    else
    {
      selected_value = *((const float *) ((const void *) (state + 0x17d0u)));
    }
    (void) FUN_001dfe60(-(1000.0f - selected_value), character, 4);
  }
  apply_character_animation_value_delta(-500.0f, character, 0);
  set_character_animation_state_mode(character, 0);
}







