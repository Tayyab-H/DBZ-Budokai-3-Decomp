#include "render_data_context.h"

#include <stdint.h>
#include <string.h>

void raise_character_status_property_if_greater(void *character, int32_t selector, int32_t candidate)
{
  const uint8_t * const bytes = (const uint8_t *) character;
  uint8_t *base = (uint8_t *)g_render_data_base;
  uint32_t key;
  int16_t *property;
  if (*(const int8_t *)(bytes + 0x2015u) != 0)
    key = *(const uint32_t *)(*(const uint32_t *)(bytes + 0x1358u) + 0x1350u);
  else
    key = *(const uint32_t *)(bytes + 0x1350u);
  property = &((int16_t *)(base + key * 0x48u + 0x897eu))[selector];
  if (*property < candidate)
  {
    *property = candidate;
  }
}
