#include <stdint.h>

#include "character_animation_controller_state.h"
#include "character_animation_state.h"
#include "character_animation_timed_random_gate.h"
#include "character_script_runtime.h"

extern uint32_t advance_pseudorandom_state(int32_t step_count);

/* Target 0x00234EA0. Returns one when an active timer expires. */
int32_t update_character_animation_timed_random_gate(void *character_state);


/* Target 0x001E8D10. */
int32_t query_character_animation_timed_random_gate(void *character_state)
{
  const uint8_t *character = (const uint8_t *) character_state;
  char new_var;
  CharacterScriptRuntimeContext *runtime_context;
  int new_var3;
  short new_var2;
  if ((*((const int8_t *) ((const void *) (character + 0x1ff8)))) < 2)
  {
    return 0;
  }
  new_var3 = 0xFFFFFFFFFFFFFFFF;
  runtime_context = g_character_script_runtime_context_pointer_00470570;
  new_var2 = runtime_context->script_input_mode_code_07e2;
  switch (new_var2)
  {
    case 3:
      if ((char) runtime_context->unknown_byte_8977 != 3)
        return 0;
      break;
  }
  return update_character_animation_timed_random_gate(character_state);
}




