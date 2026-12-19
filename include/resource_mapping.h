#ifndef DBZ3_RESOURCE_MAPPING_H
#define DBZ3_RESOURCE_MAPPING_H

#include <stdint.h>

typedef struct ResourceDescriptorHeader {
    uint32_t source_record_address;
    uint32_t subrecord_count;
} ResourceDescriptorHeader;

typedef struct ResourceMappingObject {
    uint32_t source_resource_address;
    uint8_t opaque_04[0x2040];
} ResourceMappingObject;

/* Target entry 0x0013DF20; returns storage bytes for the variable tail. */
uint32_t resource_descriptor_storage_size(void *source_record);

/* Target entry 0x0013DF40; initializes caller storage or allocates a record. */
ResourceDescriptorHeader *initialize_resource_descriptor(
    void *source_record,
    ResourceDescriptorHeader *existing_storage);

/* Target entry 0x00141280; clears and binds one 0x2044-byte mapping object. */
void initialize_resource_mapping_storage(ResourceMappingObject *object,
                                         void *source_resource);

/* Target entry 0x001412D0; records a member and its subrecord match indices. */
void populate_resource_mapping_matches(ResourceMappingObject *object,
                                       uint32_t member_index,
                                       void *member_record);

/* Target entry 0x0013C070; updates an object and its per-member match table. */
void populate_object_resource_match_indices(void *object,
                                            uint32_t member_index,
                                            void *member_record);

#endif
