#include "character_animation_state.h"
#include "render_data_context.h"

#include <stdint.h>

void reset_character_meta_control_state(void *character_state)
{
  int8_t *base = (int8_t *) g_render_data_base;
  if (base[0x8AB2] == 0)
    return;
  if (character_state != 0) goto other;
  if (1)
  {
    int32_t i;
    int8_t *p;
    base[0x8AB2] = 0;
    base[0x8AB3] = -1;
    base[0x8AAD] = 0;
    for (i = 0; i < *(int32_t *) (base + 0x88D8); i++)
    {
      *(float *) (base + i * 0x2020 + 0x14CC) = 1.0f;
    }
  }
  return;
  other:
  {
    uint8_t *state = (uint8_t *) character_state;
    if (base[0x8AB3] != *(int32_t *) (*(uint8_t **) (state + 0x1354) + 0x1350))
      return;
    base[0x8AB2] = 0;
    base[0x8AB3] = -1;
    base[0x8AAD] = 0;
    *(float *) (*(uint8_t **) (state + 0x1354) + 0xC9C) = 1.0f;
  }
}
