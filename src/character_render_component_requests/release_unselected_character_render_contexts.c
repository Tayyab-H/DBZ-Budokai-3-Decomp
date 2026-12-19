#include <stdint.h>
#include "character_animation_state.h"
#include "character_resource_context.h"
#include "character_render_resource_refresh.h"
typedef struct State {
 uint8_t p0[0x650];
 uint8_t animation0[0x52C];
 CharacterResourceContext *binding0;
 uint8_t p1[0x24];
 int32_t selected;
 uint8_t p2[0x128];
 uint8_t animation1[0x52C];
 CharacterResourceContext *binding1;
 uint8_t p3[0xAF4];
 void *record;
 int32_t p4;
 int32_t mode;
 uint8_t p5[0xB8];
 CharacterResourceContext *contexts[8];
} State;
void release_unselected_character_render_contexts(void *character_state, int32_t preserve_index)
{
  State *state;
  int32_t keep;
  int32_t index;
  State *slot;
  void *record;
  state = character_state;
  keep = preserve_index;
  if (state->mode != 0x2A)
  {
    index = 0;
    slot = state;
    do
    {
      if (index != state->selected)
      {
        record = state->record;
        if (((index != (*((int16_t *) (((uint8_t *) record) + 0x14)))) && (index != (*((int16_t *) (((uint8_t *) record) + 0x16))))) && (index != keep))
        {
          if (slot->contexts[0])
          {
            if (state->binding0 == slot->contexts[0])
            {
              select_character_animation_variant(state->animation0, -1);
              refresh_character_animation_resource_binding(state->animation0);
            }
            if (state->binding1 == slot->contexts[0])
            {
              select_character_animation_variant(state->animation1, -1);
              refresh_character_animation_resource_binding(state->animation1);
            }
            release_character_resource_context(slot->contexts[0]);
            slot->contexts[0] = 0;
          }
        }
      }
      ++index;
      slot = (State *) (((uint8_t *) slot) + 4);
    }
    while (index < 8);
  }
}

