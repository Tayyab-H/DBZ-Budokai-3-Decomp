/* Behavior reconstructions for variable object/resource records. */
#include <stdint.h>
#include <string.h>

#include "resource_mapping.h"
#include "string_match.h"

extern void *allocate_pool_block(uint32_t size, int allocation_class,
                                const char *source_name, uint32_t source_tag);

uint32_t resource_descriptor_storage_size(void *source_record)
{
    uint32_t subrecord_count = *(uint32_t *)(uintptr_t)(
        (uint32_t)(uintptr_t)source_record + 0x10u);
    return ((subrecord_count - 1u) << 3) + 0x10u;
}

ResourceDescriptorHeader *initialize_resource_descriptor(
    void *source_record,
    ResourceDescriptorHeader *existing_storage);


void initialize_resource_mapping_storage(ResourceMappingObject *object,
                                         void *source_resource)
{
    memset(object, 0, 0x2044u);
    object->source_resource_address =
        (uint32_t)(uintptr_t)source_resource;
}

void populate_resource_mapping_matches(ResourceMappingObject *object,
                                       uint32_t member_index,
                                       void *member_record);


void populate_object_resource_match_indices(void *object,
                                            uint32_t member_index,
                                            void *member_record);

