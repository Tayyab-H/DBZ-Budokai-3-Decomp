#include "character_action_dispatch.h"
#include "character_animation_state.h"
#include "render_data_context.h"

#include <stdint.h>

typedef void (*CharacterTransitionTaskCallback)(void *arguments);

typedef struct CharacterTransitionTaskArguments {
    void *character;
    void *animation_context;
    uint32_t transition_state;
    int32_t pending_count;
    CharacterTransitionTaskCallback accepted_callback;
    CharacterTransitionTaskCallback rejected_callback;
} CharacterTransitionTaskArguments;

extern void FUN_001b0b10(void *arguments);
extern void FUN_001b0810(void *arguments);

/* Target 0x001C3D10. The meaning of the record fields and the two callbacks
 * remains unresolved; their order and widths follow the target stack writes. */
int32_t try_dispatch_character_transition_action(void *character)
{
  uint8_t * const character_bytes = (uint8_t *) character;
  const int32_t pending_count = *((volatile int32_t *) ((void *) (character_bytes + 0x1ac4u)));
  CharacterTransitionTaskArguments arguments;
  volatile uint8_t * const render_data = g_render_data_base;
  if (((((pending_count > 0) && ((*((volatile int16_t *) ((void *) (render_data + 0x8944u)))) == 0)) && (!((*((volatile float *) ((void *) (character_bytes + 0x189cu)))) <= 120.0f))) && ((*((volatile int8_t *) ((void *) (render_data + 0x8ab2u)))) == 0)) && ((*((volatile uint32_t *) ((void *) (character_bytes + 0x1350u)))) != (*((volatile uint32_t *) ((void *) (render_data + 0x8900u))))))
  {
    arguments.character = character;
    arguments.animation_context = *((void **) ((void *) (character_bytes + 0x1354u)));
    arguments.transition_state = *((volatile uint32_t *) ((void *) (character_bytes + 0x1ac0u)));
    arguments.pending_count = *((volatile int32_t *) ((void *) (character_bytes + 0x1ac4u)));
    arguments.accepted_callback = FUN_001b0b10;
    arguments.rejected_callback = FUN_001b0810;
    dispatch_character_action_callback(4, &arguments);
    if ((*((volatile int16_t *) ((void *) (render_data + 0x8948u)))) >= 0)
    {
      *((volatile int32_t *) ((void *) (((uint8_t *) character) + 0x1ac4u))) = 0;
      return 1;
    }
  }
  if ((uint8_t *) character)
  {
    return 0;
    *((volatile int32_t *) ((void *) (((uint8_t *) character) + 0x1ac4u))) = 0;
    arguments.character = character;
  }
  else
  {
    return 0;
    *((volatile int32_t *) ((void *) (((uint8_t *) character) + 0x1ac4u))) = 0;
    arguments.character = character;
  }
}




