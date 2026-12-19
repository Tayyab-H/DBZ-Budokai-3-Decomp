#include <stdint.h>

#include "character_animation_controller_state.h"
#include "character_animation_response_roll.h"
#include "character_script_runtime.h"

extern uint32_t advance_pseudorandom_state(int32_t step_count);

/* Target 0x00234D50. The returned 0/1/2 meaning is not yet established. */
int32_t roll_character_animation_response_variant(void *character_state);


/* Target 0x001E8C90. */
int32_t query_character_animation_response_variant(void *character_state)
{
  const uint8_t *character = (const uint8_t *) character_state;
  CharacterScriptRuntimeContext *runtime_context;
  int16_t new_var;
  if ((*((const int8_t *) ((const void *) (character + 0x1ff8)))) < 2)
  {
    return 0;
  }
  runtime_context = g_character_script_runtime_context_pointer_00470570;
  new_var = runtime_context->script_input_mode_code_07e2;
  switch (new_var)
  {
    case 3:
      if (((char) runtime_context->unknown_byte_8977) != 3)
        return 0;
      break;
  }
  if (0)
  {
    return 0;
  }
  return roll_character_animation_response_variant(character_state);
}

