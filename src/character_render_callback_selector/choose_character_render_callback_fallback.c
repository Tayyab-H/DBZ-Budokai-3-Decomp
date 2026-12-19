#include <stdint.h>

#include "character_animation_state.h"
#include "character_animation_controller_state.h"
#include "animation_hyper_mask_lookup.h"
#include "character_render_callback_selector.h"
#include "character_script_runtime.h"
#include "resource_graph_parser.h"
#include "render_state_helpers.h"
#include "vector_math.h"

extern uint32_t advance_pseudorandom_state(int32_t step_count);

#define DBZ3_ADDR_ACTION_STATE_COMMAND_TABLE 0x0044fb30u

/* The target carries this value in callee-saved f20 when a D rule has no
 * explicit lower bound. Preserve that register input until the rule uses it. */
extern asm float capture_incoming_f20(void);


/* Target 0x001E94C0. This returns a callback-table selector. The meanings of
 * the numeric cases and the two delegated selector queries are still open. */
int32_t select_character_render_callback_from_animation_state(
    void *character_state);


/* Target 0x002CC240. Mask bits are overridden in the target's listed order. */
int64_t select_hyper_render_callback(void *character_state);


/* Target 0x002CA5D0. Advances the special hyper-context callback sequence. */
int32_t advance_hyper_render_callback_state(void *character_state);


extern CharacterAnimationControllerState D_0058BBB0[];

/* Target 0x00236090. The child routine's return value passes through in v0. */
int32_t choose_character_render_callback_fallback(void *character_state)
{
  const uint8_t *character = (const uint8_t *) character_state;
  const int32_t controller_index = *((const int32_t *) ((const void *) (character + 0x1350u)));
  const CharacterAnimationControllerState *row = &D_0058BBB0[controller_index];
  if ((0 - 1) >= row->mode_sentinel_42)
  {
    return select_character_render_fallback_action(character_state);
  }
  return evaluate_character_animation_rule_script(character_state);
}



/* Target 0x002316D0. Evaluates the linked animation row's rule string. */
int32_t evaluate_character_animation_rule_script(void *character_state);

