/* Behavior reconstruction of the Planet collection builder at 0x001F8AA0. */
#include <stdint.h>
#include <string.h>

#include "callback_record_registry.h"
#include "motion_object.h"
#include "planet_record_groups.h"
#include "resource_mapping.h"

extern void *allocate_pool_block(uint32_t size, int allocation_class,
                                const char *source_name, uint32_t source_tag);
extern uint32_t FUN_001a50f0(uint32_t resource_context, uint32_t resource_key);
extern uint32_t FUN_00209540(uint32_t resource, uint32_t flags,
                             uint32_t argument);
extern void FUN_00209a90(uint32_t resource, const void *initial_values);

#define DBZ3_ADDR_PLANET_CALLBACK_NAME 0x004698a8u
#define DBZ3_ADDR_PLANET_RESOURCE_CONTEXT 0x0051cd0cu
#define DBZ3_ADDR_PLANET_INITIAL_VALUES 0x0044b510u

void register_planet_callback_record(uint32_t resource_selector);


void initialize_planet_element_record(void *source_record,
                                      PlanetElementRecord *destination);


extern void copy_scene_row_values_into_first_planet_object(
    PlanetCollectionRecord *record,
    uint32_t group_index);


void initialize_planet_collection_record(uint32_t group_index,
                                         void *source_record,
                                         PlanetCollectionRecord *destination);


void *build_planet_collection_records(void *group_input);


extern char D_004698D8[];
extern void memset_001258f8(uint32_t destination, int value, int32_t size);

void initialize_planet_context_record(PlanetContextRecord *context)
{
  int32_t index;
  uint8_t *source = (uint8_t *) ((uintptr_t) context->planet_source_address);
  int32_t destination_offset;
  int32_t source_offset;
  if ((*((int32_t *) (source + 4))) > 0)
  {
    context->collection_records_address = (uint32_t) ((uintptr_t) build_planet_collection_records(source));
  }
  if ((*((int32_t *) (source + 8))) > 0)
  {
    context->component_count = *((int32_t *) (source + 8));
    context->component_records_address = (uint32_t) ((uintptr_t) allocate_pool_block((*((int32_t *) (source + 8))) << 5, 0, D_004698D8, 0x59A));
    memset_001258f8(context->component_records_address, 0, (*((int32_t *) (source + 8))) << 5);
    index = 0;
    if (0 < (*((int32_t *) (source + 8))))
    {
      destination_offset = 0;
      source_offset = 0;
      do
      {
        initialize_planet_element_record(*((void **) (((uint8_t *) ((uintptr_t) (*((uint32_t *) (source + 0x24))))) + source_offset)), (PlanetElementRecord *) (((uint8_t *) ((uintptr_t) context->component_records_address)) + destination_offset));
        index += 1;
        destination_offset += 0x20;
        source_offset += 4;
      }
      while (index < (*((int32_t *) (source + 8))));
    }
  }
}




