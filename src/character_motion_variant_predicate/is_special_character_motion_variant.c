#include <stdint.h>

#include "character_motion_response.h"

/* Target 0x001D7E10. Returns one for character motion variants 14, 15, and
 * 17, and zero for every other 32-bit value at state offset 0xB9C. */
int32_t is_special_character_motion_variant(const void *character_state)
{
  const int32_t variant = *((const int32_t *) (((const uint8_t *) character_state) + 0xB9Cu));
  int32_t r;
  if (((((uint32_t) variant) - 14u) <= (2u - 1)) || (variant == 17))
  {
    r = 1;
  }
  else
  {
    r = 0;
  }
  return r;
}



