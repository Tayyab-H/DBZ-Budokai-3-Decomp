#include <stdint.h>

#include "character_animation_controller_state.h"
#include "character_animation_random_probability.h"
#include "character_script_runtime.h"

/* Target 0x00234C90. The descriptor halfword is a fixed-point percentage. */
int32_t should_roll_character_animation_probability(void *character_state);


/* Target 0x001E8C10. */
int32_t query_character_animation_random_probability(void *character_state)
{
  const uint8_t *character = (const uint8_t *) character_state;
  CharacterScriptRuntimeContext *runtime_context;
  int32_t result;
  if (((const int8_t *) character)[0x1ff8] < 2)
  {
    return 0;
  }
  runtime_context = g_character_script_runtime_context_pointer_00470570;
  switch (runtime_context->script_input_mode_code_07e2)
  {
    case 3:
      if (((const int8_t *) runtime_context)[0x8977] != 3)
        return 0;
      break;
  }
  return should_roll_character_animation_probability(character_state);
}
