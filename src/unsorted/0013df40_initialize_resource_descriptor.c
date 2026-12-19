/* Behavior reconstructions for variable object/resource records. */
#include <stdint.h>
#include <string.h>

#include "resource_mapping.h"
#include "string_match.h"

extern void *allocate_pool_block(uint32_t size, int allocation_class,
                                const char *source_name, uint32_t source_tag);

uint32_t resource_descriptor_storage_size(void *source_record);


ResourceDescriptorHeader *initialize_resource_descriptor(void *source_record, ResourceDescriptorHeader *existing_storage)
{
  uint32_t source_address = (uint32_t) ((uintptr_t) source_record);
  uint32_t destination_address = (uint32_t) ((uintptr_t) existing_storage);
  uint32_t subrecord_index;
  uint32_t *pair;
  if (existing_storage == 0)
  {
    existing_storage = allocate_pool_block(resource_descriptor_storage_size((void *)(uintptr_t)source_address), 0, "amObject.c", 0x8au);
    destination_address = (uint32_t)(uintptr_t)existing_storage;
  }
  *((uint32_t *) ((uintptr_t) destination_address)) = source_address;
  *((uint32_t *) ((uintptr_t) (destination_address + 4u))) = *((uint32_t *) ((uintptr_t) (source_address + 0x10u)));
  {
    uint32_t *header = (uint32_t *) ((uintptr_t) destination_address);
    pair = header + 2;
    for (subrecord_index = 0; ((int32_t) subrecord_index) < ((int32_t) header[1]);)
    {
      pair[0] = 0;
      pair[1] = 0;
      ++subrecord_index;
      pair += 2;
    }

  }
  return (ResourceDescriptorHeader *) ((uintptr_t) destination_address);
}





void initialize_resource_mapping_storage(ResourceMappingObject *object,
                                         void *source_resource);


void populate_resource_mapping_matches(ResourceMappingObject *object,
                                       uint32_t member_index,
                                       void *member_record);


void populate_object_resource_match_indices(void *object,
                                            uint32_t member_index,
                                            void *member_record);
