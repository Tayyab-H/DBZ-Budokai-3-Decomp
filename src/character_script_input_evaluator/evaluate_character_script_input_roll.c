#include <stdint.h>

#include "character_script_input_evaluator.h"

extern uint32_t advance_pseudorandom_state(int32_t step_count);
extern uint8_t D_0058BBB0[];

int32_t evaluate_character_script_input_roll(void *character_script_context, const CharacterScriptInputRollRequest *request)
{
  uint8_t *character = (uint8_t *) character_script_context;
  int32_t q = request->query_counter;
  CharacterScriptInputSelectionState *state = (CharacterScriptInputSelectionState *) (D_0058BBB0 + *(int32_t *)(character + 0x1350) * 0xc0);
  uint8_t *anim = (uint8_t *) state->animation_descriptor_08;
  int32_t threshold;
  uint8_t *alt;
  int32_t r;
  if (state->query_counter_3c < q)
  {
    state->query_counter_3c = q;
    return 0;
  }
  if (state->query_counter_3c - q < 0x14)
  {
    return 0;
  }
  state->query_counter_3c = q;
  alt = *(uint8_t **)(character + 0x17a0);
  threshold = anim[0x122];
  if (alt != 0 && (*(uint32_t *)(alt + 0x20) & 0x40000000u))
  {
    threshold = anim[0x123];
  }
  if ((int32_t)((advance_pseudorandom_state(0x20) / 10u) % 100u) < threshold)
    r = 1;
  else
    r = -1;
  state->query_counter_3c = 0;
  return r;
}
