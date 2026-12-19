#include "character_script_query_actions.h"

#include "character_animation_state.h"
#include "character_animation_selector_count.h"
#include "character_health_delta.h"
#include "character_render_selector_query.h"
#include "character_render_slot_status.h"
#include "character_script_runtime.h"
#include "collision_height_query.h"

/* Target 0x001CDC30. Argument 0 is the character-state index. */
uint32_t query_character_collision_height_difference(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CDD20. Argument 0 is the character-state index. */
uint32_t update_and_store_character_forward_vector(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CDFD0. Arguments are signed health amount, character index. */
uint32_t apply_negative_character_health_delta_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CE080. Arguments are signed health amount, flags, state index. */
uint32_t apply_character_health_delta_with_action_gates(uint64_t unused_action_state, ScriptVmContext *context)
{
  const uint32_t *arguments;
  CharacterScriptRuntimeContext *runtime;
  int32_t new_var2;
  void *character_state;
  uint32_t flags;
  int32_t new_var;
  (void) unused_action_state;
  arguments = (const uint32_t *) ((unsigned long) context->registers[0][11]);
  runtime = g_character_script_runtime_context_pointer_00470570;
  character_state = (void *) ((unsigned long) runtime->state_by_controller[arguments[2]]);
  new_var2 = (int32_t) arguments[0];
  flags = arguments[1];
  new_var = new_var2;
  if (runtime->gate_word_894c || runtime->gate_byte_8ab8)
  {
    flags |= 0x8000u;
  }
  context->registers[0][0] = (uint32_t) apply_character_health_delta(character_state, new_var, flags);
  return 1;
}




/* Target 0x001CE110. Select the current character's render-resource value;
 * a special metadata selector may suppress its signed-byte fallback. */
uint32_t query_character_render_resource_value_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CF760. Store the selected character slot's readiness/status
 * value in VM word 0. */
uint32_t query_character_render_slot_status_action(
    uint64_t unused_action_state, ScriptVmContext *context);

