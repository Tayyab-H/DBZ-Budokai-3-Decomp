#include "character_animation_state.h"

#include <stdint.h>

extern void FUN_00218440(int32_t dispatch_index,
                         const void *request_record);
extern void FUN_001e9b00(int32_t mode, int32_t command,
                         uint32_t selection_mask, void *output_record,
                         float offset, float scale);

/* Target 0x001E3010. Finalize the current animation request, optionally
 * dispatching its selected type-1 table entry before resetting the timer. */
void finalize_character_animation_request(void *character_state)
{
  uint8_t *state = (uint8_t *) character_state;
  int32_t new_var;
  const float timer = *((const float *) ((const void *) (state + 0x1848u)));
  if (timer < 0.0f)
  {
    return;
  }
  if (!(timer <= 0.0f))
  {
    struct AnimationRequestRecord
    {
      uint8_t unknown_prefix[0x0c];
      int32_t request_kind;
      uint32_t character_context;
      int32_t selector;
      uint32_t unknown_word;
      uint32_t selected_value;
      uint8_t unknown_tail[0x10];
    } request;
    uint8_t *table;
    uint8_t *entry;
    int16_t entry_count;
    int32_t search_index;
    int16_t value_index;
    uint32_t values_base;
    uint32_t value_offset;
    entry = state;
    entry = entry + 0x200du;
    request.character_context = *((const uint32_t *) ((const void *) (state + 0x1350u)));
    request.selector = (new_var = (int32_t) (*((const int8_t *) ((const void *) entry))));
    request.request_kind = 3;
    table = (uint8_t *) ((uintptr_t) (*((const uint32_t *) ((const void *) (state + 0xb74u)))));
    ;
    entry = (uint8_t *) ((uintptr_t) (*((const uint32_t *) ((const void *) (table + 0x2cu)))));
    for (search_index = 0; search_index < (*((const int32_t *) ((const void *) (table + 0x28u)))); ++search_index)
    {
      if ((*((const uint16_t *) ((const void *) entry))) != 1)
      {
        entry += 8u;
      }
    }

    value_index = *((const int16_t *) ((const void *) (entry + 2u)));
    values_base = *((const uint32_t *) ((const void *) (entry + 4u)));
    value_offset = ((uint32_t) (((int32_t) value_index) - 1)) << 4;
    request.selected_value = *((const uint16_t *) ((uintptr_t) (values_base + value_offset)));
    FUN_00218440(9, &request);
    FUN_001e9b00(1, 0x21, 0, 0, 0.0f, 1.0f);
  }
  state[0x2001u] = 1;
  *((float *) ((void *) (state + 0x184cu))) = 1.0f;
  *((float *) ((void *) (state + 0x1848u))) = -1.0f;
}




