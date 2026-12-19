#include "character_animation_state.h"
#include "character_audio_resource_request.h"
#include "render_data_context.h"
#include <stdint.h>

extern void FUN_001B05E0(float first, float second, int32_t third);
extern void FUN_00219340(float value, void *view_record);
extern void FUN_00226030(int32_t event_code, const void *event_record);
extern void FUN_002470B0(int64_t result, uint64_t packed_state_event);

void complete_character_action_mode_transition(void)
{
  volatile uint8_t *render_data = g_render_data_base;
  union 
  {
    uint64_t packed;
    uint32_t words[2];
  } event;
  uint32_t mode_event[4];
  if ((*((int8_t *) (render_data + 0x8AB9))) != 0)
  {
    uint32_t new_var;
    render_data[0x8AB9] = 0;
    render_data[0x8AAD] = 0;
    reset_character_meta_control_state(0);
    FUN_001B05E0(0.0f, 0.2f, 0);
    event.words[1] = 4;
    event.words[0] = *((uint32_t *) (render_data + 0x8934));
    FUN_002470B0(-1, event.packed);
    event.words[0] = *((uint32_t *) (render_data + 0x8938));
    FUN_002470B0(-1, event.packed);
    mode_event[0] = -1;
    mode_event[1] = 0;
    FUN_00226030(0x2E, mode_event);
    reset_character_audio_resource_request_state((CharacterAudioResourceRequestRecord *) ((render_data + (((*((int32_t *) ((*((uint8_t **) (render_data + 0x8934))) + 0x1350))) + 3) * 32)) + 0x5C4));
    new_var = (*((int32_t *) ((*((uint8_t **) (render_data + 0x8934))) + 0x1350))) + 3;
    new_var = new_var * 32;
    FUN_00219340(1.0f, (void *) ((render_data + new_var) + 0x5C4));
  }
}


