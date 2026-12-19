#ifndef DBZ3_CHARACTER_COMPONENT_LIFECYCLE_H
#define DBZ3_CHARACTER_COMPONENT_LIFECYCLE_H

#include <stdint.h>

#include "character_component_resources.h"

void release_character_file_resource_record(
    CharacterFileResourceRecord *record);
void release_character_cloth_component_allocation(void *allocation);
void release_character_component_allocation(void *allocation);
void release_character_component_container(void *container);

#endif
