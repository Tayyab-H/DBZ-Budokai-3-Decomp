#include "character_audio_resource_request.h"

#include "audio_routes.h"
#include "character_animation_action_record.h"
#include "character_animation_state.h"
#include "render_data_context.h"
#include "tcb_scheduler.h"

#include <stdint.h>


/* Target 0x002194C0. Validate the category/selection pair, request its
 * resource on the chosen route, and publish the observed transition fields. */
void configure_character_audio_resource_request(CharacterAudioResourceRequestRecord *record, int32_t category, int32_t selection, int32_t route_index)
{
  extern int32_t * volatile D_0044F2F0[];
  if ((category < 0) || (category >= 121))
  {
    return;
  }
  if ((selection < 0) || (selection >= g_character_audio_resource_selection_counts_0044f4e0[category]))
  {
    return;
  }
  if (D_0044F2F0[category][selection] == -1)
  {
    return;
  }
  record->flags_10 |= 1u;
  record->category_14 = (int16_t) category;
  record->selection_16 = (int16_t) selection;
  record->resource_state_08 = request_audio_resource_on_route(route_index, ((uint32_t) D_0044F2F0[category][selection]) | 0x20000u, 0);
  set_audio_route_state(record->resource_state_08, 1);
  record->transition_state_0c = 2;
  record->transition_value_18 = *((volatile const float *) ((const void *) (g_render_data_base + 0x8908)));
}




/* Target 0x00219410. Start the selected request, then advance state 1 or 2
 * to state 3 while turning its associated audio route off. */
void begin_character_audio_resource_transition(
    CharacterAudioResourceRequestRecord *record,
    int32_t category, int32_t selection, int32_t route_index);


/* Target 0x00219470. Advance an already-configured request from state 1 or
 * state 2 to state 3 and turn its associated audio route off. */
void advance_character_audio_resource_transition(
    CharacterAudioResourceRequestRecord *record);


/* Target 0x001D9D20. Resolve the current animation selection, then dispatch
 * the signed event value through the three observed resource-action ranges. */
void dispatch_character_animation_resource_event(
    void *character_state, int32_t event_value);


/* Target 0x001D9EB0. Resolve the random-action encodings used by animation
 * events, reset the old action/track state, then start the selected action. */
void dispatch_character_animation_action(void *character_state,
                                         int32_t action_id);
