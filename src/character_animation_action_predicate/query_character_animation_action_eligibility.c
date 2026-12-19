#include <stdint.h>

#include "character_animation_action_predicate.h"
#include "character_script_runtime.h"

extern void *FUN_001ea230(void);

/* Target 0x00234C20. */
int32_t is_character_animation_action_eligible(void *character_state);


/* Target 0x001E8B90. */
int32_t query_character_animation_action_eligibility(void *character_state)
{
  const uint8_t *character = (const uint8_t *) character_state;
  CharacterScriptRuntimeContext *runtime_context;
  int16_t new_var;
  const int8_t animation_enable = *((const int8_t *) ((const void *) (character + 0x1ff8)));
  if (animation_enable < 2)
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
  return is_character_animation_action_eligible(character_state);
}


