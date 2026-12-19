/* Behavior reconstruction of scene-effect callback record groups. */
#include <stdint.h>

#include "callback_record_registry.h"
#include "dynamic_callback_records.h"
#include "lens_flare_callback.h"
#include "scene_effect_callback_groups.h"
#include "scene_effect_template_init.h"
#include "static_callback_record.h"

extern void prepare_dual_context_records(uint32_t selector);

void register_bg_callback_record_for_index(uint32_t index);


void register_bg_callback_records_for_later_context_range(void);


void register_static_callback_records_for_active_context_range(void)
{
  uint32_t active_context_index = *((uint32_t *) ((uintptr_t) 0x0051cd20u));
  uint32_t descriptor_array = *((uint32_t *) ((uintptr_t) 0x0051cd14u));
  uint32_t descriptor_address = descriptor_array + (active_context_index * 0x24u);
  uint32_t context_state_address = *((uint32_t *) ((uintptr_t) (descriptor_address + 0x04u)));
  int32_t index = *((int32_t *) ((uintptr_t) (context_state_address + 0x80u)));
  int32_t range_count = *((int32_t *) ((uintptr_t) (context_state_address + 0x84u)));
  int32_t end = (int32_t) (((uint32_t) range_count) + ((uint32_t) index));
  if (index < end)
  {
    do
    {
      register_static_callback_record_for_index((uint32_t) index);
      index = (int32_t) (((uint32_t) index) + 1u);
    }
    while (index < end);
  }
}


void register_ground_callback_record_for_index(uint32_t index);


void register_ground_callback_records_for_active_context(void);


void dispatch_scene_effect_callback_for_current_row(void);


void initialize_scene_effect_callback_records_for_current_row(void);

