#include "render_data_context.h"

#include <stdint.h>
#include <string.h>

#define CHARACTER_STATUS_KEY(bytes) \
    (*(const int8_t *)((bytes) + 0x2015u) == 0 \
         ? *(const uint32_t *)(const void *)((bytes) + 0x1350u) \
         : *(const uint32_t *)(uintptr_t)( \
               *(const uint32_t *)(const void *)((bytes) + 0x1358u) + \
               0x1350u))

#define CHARACTER_STATUS_PROPERTY(key, selector) \
    ((volatile int16_t *)(void *)( \
        g_render_data_base + (uint32_t)(key) * 0x48u + \
        (uint32_t)(selector) * 2u + 0x897eu))

/* Target 0x001D9A10. Initialize one 0x48-byte status-property row. */
void *initialize_character_status_property_record(void *character_state);


/* Target 0x001D9900. The short addition wraps at the target store width. */
void add_character_status_property_value(
    void *character, int32_t selector, int16_t delta);


/* Target 0x001D9960. The indexed write is accepted only for 0..34. */
void set_character_status_property_value_if_valid(void *character, int32_t selector, uint16_t value)
{
  const uint8_t * const bytes = (const uint8_t *) character;
  const int8_t linked = *((const int8_t *) (bytes + 0x2015u));
  volatile uint8_t * const render_data = g_render_data_base;
  uint32_t key;
  volatile uint16_t *property;
  if (linked != 0)
  {
    const uint32_t linked_character = *((const uint32_t *) ((const void *) (bytes + 0x1358u)));
    key = *((const uint32_t *) ((uintptr_t) (linked_character + 0x1350u)));
  }
  else
  {
    key = *((const uint32_t *) ((const void *) (bytes + 0x1350u)));
  }
  property = (volatile uint16_t *) ((void *) ((render_data + (key * 0x48u)) + 0x897eu));
  if ((selector >= 0) && (selector < 0x23))
  {
    property[selector] = value;
  }
}


/* Target 0x001D99C0. */
int16_t get_character_status_property_value(
    void *character, int32_t selector);


/* Target 0x001D98A0. */
void raise_character_status_property_if_greater(
    void *character, int32_t selector, int16_t candidate);

