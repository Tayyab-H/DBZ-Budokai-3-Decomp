#include "character_pair_link.h"

#include "render_data_context.h"

#include <stdint.h>

/* Target 0x001D96F0. Clear every installed peer link and restore the paired
 * signed-halfword value on both records. The roles of +0x13A4 and the link
 * flag remain provisional. */
void clear_all_character_pair_links(void)
{
  volatile uint8_t * const render_data = g_render_data_base;
  int new_var;
  uint8_t *record = ((uint8_t *) ((uintptr_t) render_data)) + 0x830u;
  int32_t index = 0;
  if (0 < (*((volatile int32_t *) ((void *) (render_data + 0x88d8u)))))
  {
    do
    {
      uint8_t * const peer = *((uint8_t **) ((void *) (record + 0x1358u)));
      if (peer != 0)
      {
        const int16_t saved_value = *((int16_t *) ((void *) (record + 0x13a4u)));
        *((int16_t *) ((void *) (record + 0x13a4u))) = *((int16_t *) ((void *) (peer + 0x13a4u)));
        *((int16_t *) ((void *) (peer + 0x13a4u))) = saved_value;
        *((uint32_t *) ((void *) (record + 0x1358u))) = 0;
        *((int8_t *) ((void *) (record + 0x2015u))) = 0;
      }
      record += 0x2020u;
      ++index;
    }
    while (index < (*((volatile int32_t *) ((void *) (render_data + 0x88d8u)))));
  }
}



/* Target 0x001D9760. Toggle off the current peer when passed null or the same
 * peer; otherwise swap the observed halfword with the requested peer and
 * install that link. */
void set_character_pair_link(void *character_state, void *peer_state);

