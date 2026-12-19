#ifndef DBZ3_PLANET_RECORD_GROUPS_H
#define DBZ3_PLANET_RECORD_GROUPS_H

#include <stdint.h>

typedef struct PlanetCollectionRecord {
    uint32_t group_index;
    uint32_t source_record_address;
    uint32_t child_count;
    uint32_t child_records_address;
    uint8_t opaque_10[0x14];
} PlanetCollectionRecord;

typedef struct PlanetContextRecord {
    uint8_t opaque_00[0x20];
    uint32_t planet_source_address;
    uint8_t opaque_24[0x10];
    uint32_t collection_records_address;
    uint32_t component_count;
    uint32_t component_records_address;
} PlanetContextRecord;

typedef struct PlanetElementRecord {
    uint32_t source_record_address;
    uint32_t resource_address;
    uint32_t primary_state_address;
    uint32_t secondary_state_address;
    uint32_t trailing_state_address;
    uint8_t opaque_14[0x0C];
} PlanetElementRecord;

/* Target entry 0x001F8420; constructs one 0x20-byte leaf record. */
void initialize_planet_element_record(void *source_record,
                                      PlanetElementRecord *destination);

/* Target entry 0x001F89D0; initializes one 0x24-byte collection record. */
void initialize_planet_collection_record(uint32_t group_index,
                                         void *source_record,
                                         PlanetCollectionRecord *destination);

/* Targets 0x001F8740 and 0x001F8C30; connect matching source records. */
void link_planet_record_members(void *source_record,
                                PlanetCollectionRecord *collection);
void bind_planet_context_resource_references(PlanetContextRecord *context);

/* Target entry 0x001F8AA0; returns null when the signed input count is <= 0. */
void *build_planet_collection_records(void *group_input);

/* Target entry 0x001F8DE0; fills the three observed context fields. */
void initialize_planet_context_record(PlanetContextRecord *context);

/* Target entry 0x001F7120; registers the in-image Planet callback record. */
void register_planet_callback_record(uint32_t resource_selector);

#endif
