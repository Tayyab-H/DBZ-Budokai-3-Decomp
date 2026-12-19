#include <stdint.h>

#include "character_render_component_requests.h"
#include "character_slot_resource_setup.h"
#include "render_data_context.h"

void *prepare_active_character_render_slot_resources(void *input_records)
{
  uint8_t *record = (uint8_t *) input_records;
  volatile uint8_t *base = g_render_data_base;
  volatile uint8_t *render_slot;
  void *result = 0;
  int32_t index;
  render_slot = base + 0x830u;
  prepare_character_slot_resource_records((uint8_t *) input_records);
  for (index = 0; index < 4; index++)
  {
    if (index < (*((volatile int32_t *) (base + 0x88d8u))))
    {
      void *published;
      *((volatile int32_t *) (render_slot + 0x1350u)) = index;
      published = (void *) request_character_render_variant_resources((void *) render_slot, (const CharacterRenderVariantSelectionRecord *) (record + 0x10u));
      if (published != 0)
      {
        result = published;
      }
    }
    else
    {
      *((volatile int32_t *) (render_slot + 0x1350u)) = -1;
    }
    render_slot += 0x2020u;
    record += 0x50u;
  }

  return result;
}

