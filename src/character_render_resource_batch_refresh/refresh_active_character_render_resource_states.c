#include <stdint.h>

#include "character_render_resource_refresh.h"
#include "render_data_context.h"

/* Target 0x001C9310. Refresh each active character render record and copy its
 * resource-record selector into the paired signed halfword field. */
void refresh_active_character_render_resource_states(void)
{
  volatile uint8_t *render_base = g_render_data_base;
  volatile uint8_t *slot = render_base + 0x830u;
  volatile int32_t *count_page;
  int32_t index = 0;
  volatile uint8_t *new_var2;
  int32_t active_count = ((volatile int32_t *) ((void *) (render_base + 0x10000u)))[-7626];
  if (0 < active_count)
  {
    do
    {
      volatile uint8_t *resource_record;
      refresh_character_render_resource_state((void *) slot);
      *((volatile int16_t *) ((void *) (slot + 0x13a6u))) = (int16_t) index;
      resource_record = (volatile uint8_t *) ((uintptr_t) (*((volatile uint32_t *) ((void *) (slot + 0x1cf4u)))));
      *((volatile int16_t *) ((void *) (slot + 0x13a4u))) = *((volatile int16_t *) ((void *) (resource_record + 0x1au)));
      ++index;
      new_var2 = (volatile uint8_t *) g_render_data_base;
      slot += 0x2020u;
      count_page = (volatile int32_t *) ((void *) (new_var2 + 0x10000u));
      active_count = count_page[-7626];
    }
    while (index < active_count);
  }
}




