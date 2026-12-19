#include <stdint.h>

#include "character_script_input_evaluator.h"
#include "character_script_input_query_callbacks.h"
#include "character_script_runtime.h"
#include "animation_hyper_mask_lookup.h"

extern uint32_t advance_pseudorandom_state(int32_t step_count);

/* Target 0x001E8A30. */
int32_t query_character_script_input_low_mask(void *character_state);


/* Target 0x001E8AF0. */
int32_t query_character_script_input_roll(void *character_state);


/* Target 0x001E89B0. The observed gate paths all return zero. */
int32_t query_character_script_input_disabled_a(void *character_state);


/* Target 0x001E89F0. The observed gate paths all return zero. */
int32_t query_character_script_input_disabled_b(void *character_state);


/* Target 0x001E8740. The range evaluator at 0x00233850 remains separate. */
int32_t query_character_script_input_range(void *character_state)
{
  CharacterScriptRuntimeContext *runtime_context = g_character_script_runtime_context_pointer_00470570;
  const uint8_t *character = (const uint8_t *) character_state;
  const uint8_t *related_state;
  CharacterScriptInputRangeRequest request;
  if ((runtime_context->fade_transition_gate == 0) || ((*((const int16_t *) ((const void *) (character + 0x1ad0)))) == 0))
  {
    return 0;
  }
  if ((runtime_context->script_input_mode_code_07e2 == 3) && (*((const int8_t *) &runtime_context->unknown_byte_8977) != 3))
  {
    return 0;
  }
  ;
  request.current_controller_matches = (*((const int32_t *) ((const void *) (character + 0x1350)))) == runtime_context->current_controller_index_894a;
  request.query_counter = *((const int16_t *) ((const void *) (character + 0x1ad2)));
  request.character_value_1ad4 = *((const int16_t *) ((const void *) (character + 0x1ad4)));
  request.character_float_1ad8_as_int = (int32_t) (*((const float *) ((const void *) (character + 0x1ad8))));
  request.character_float_1adc_as_int = (int32_t) (*((const float *) ((const void *) (character + 0x1adc))));
  request.related_value_1ad4 = *((const int16_t *) ((const void *) (((const uint8_t *) ((uintptr_t) (*((const uint32_t *) ((const void *) (character + 0x1354)))))) + 0x1ad4)));
  request.related_float_1adc_as_int = (int32_t) (*((const float *) ((const void *) (((const uint8_t *) ((uintptr_t) (*((const uint32_t *) ((const void *) (character + 0x1354)))))) + 0x1adc))));
  return evaluate_character_script_input_range(character_state, &request);
}




/* Target 0x001E8830. */
int32_t query_character_script_input_mask_with_mode_override(
    void *character_state,
    int16_t requested_mask);

