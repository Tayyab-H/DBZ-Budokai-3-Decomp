#include "character_animation_script_actions.h"

#include "character_animation_state.h"
#include "character_animation_meta_control.h"
#include "character_resource_selector.h"
#include "character_script_runtime.h"
#include "tcb_scheduler.h"
#include "vector_math.h"

#define CHARACTER_PLAY_THREAD_NAME_ADDRESS 0x004692b0u

typedef struct CharacterPlayThreadTask {
    uint8_t opaque_00_2f[0x30];
    uint32_t elapsed_frames;       /* +0x30 */
    float duration;                /* +0x34 */
    uint32_t update_callback;      /* +0x38 */
    uint8_t *animation_state;      /* +0x3c */
    int32_t requested_track;       /* +0x40 */
} CharacterPlayThreadTask;

/* Target 0x001CE610. Register a delayed animation-track request from the
 * script's four-word argument block. The request fires on the first
 * unpaused frame whose accumulated frame delta reaches its duration. */
uint32_t register_character_play_thread_script_action(
    const uint32_t *action_state, ScriptVmContext *context);


/* Target 0x001CEDE0. Store two degree values as 16.16 turns, save the
 * associated scalar, and dispatch character state action 0x14. */
uint32_t set_character_animation_rotation_angles_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CEE80. Update one rotation component and dispatch action 0x14.
 * The third script word is stored as its low byte without float conversion. */
uint32_t set_character_animation_rotation_component_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CED20. Set the parameter for state action 0x12 unless that
 * action is already active, then choose between actions 0x12 and 0x10 from
 * the character's two mode bytes. */
uint32_t apply_character_animation_state_parameter_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CEF00. Copy the script parameters used by state action 0x10,
 * clear its parameter selector, and dispatch that action. */
uint32_t set_character_animation_action_10_parameters(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CEFF0. Dispatch the default character state action (zero). */
uint32_t dispatch_character_state_action_zero_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CEF60. Build a scaled normalized direction from this
 * character's vector and its linked state's vector, then dispatch 0x11. */
uint32_t set_character_animation_state_11_direction_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CD5B0. Arguments are slot index, character-state index. */
uint32_t process_character_animation_slot_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CD640; this forwards to the instruction-identical twin. */
uint32_t process_character_animation_slot_action_twin(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CE2A0. Arguments are requested index, animation-subrecord
 * index, and character-state index. */
uint32_t select_character_animation_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CD930. Arguments are resource index, character-state index. */
uint32_t store_character_resource_selector_result(
    uint64_t unused_action_state, ScriptVmContext *context);


extern CharacterScriptRuntimeContext *D_00470570;
/* Target 0x001CE220. Request a meta-control transition on the selected
 * character animation subrecord. */
uint32_t register_character_meta_control_script_action(uint64_t unused_action_state, ScriptVmContext *context)
{
  const uint32_t *arguments;
  int32_t value;
  uint32_t index[2];
  uint32_t subrecord;
  uint8_t *character_state;
  uint8_t *animation_state;
  arguments = (const uint32_t *) ((uintptr_t) context->registers[0][11]);
  value = arguments[0];
  index[0] = arguments[2] * 4;
  subrecord = arguments[1];
  character_state = *(uint8_t **)((uint8_t *)(index[0] + (uintptr_t)D_00470570) + 0x8934);
  animation_state = character_state + subrecord * 0x680u + 0x650u;
  if (subrecord == 0)
  {
    register_character_meta_control_transition_for_character(character_state, value);
  }
  else
  {
    register_character_meta_control_transition(animation_state, value);
  }
  return 1;
}



/* Target 0x001CE4E0. A changed signed mode byte resets the character's
 * animation transform and selects state 9 for zero or state 3 otherwise. */
uint32_t set_character_animation_mode_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CE560. The script's first argument selects mode 0 or 1. */
uint32_t set_character_animation_state_mode_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CE5B0. Arguments select a character state and one 0x680-byte
 * animation subrecord whose track-selection fields are reset. */
uint32_t reset_character_animation_track_action(
    uint64_t unused_action_state, ScriptVmContext *context);

