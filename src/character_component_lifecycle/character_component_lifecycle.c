#include "character_component_lifecycle.h"

extern void release_file_request(void *request, int release_option);
extern void release_file_work_reference(void *work_reference);
extern void release_pool_block(void *allocation);

/* Target 0x001D0E40. A nonnull payload/release gate at +0x20 selects the
 * work-reference release for the handle at +0x28; otherwise it is a request. */
void release_character_file_resource_record(
    CharacterFileResourceRecord *record);


/* Target 0x001D2720. */
void release_character_cloth_component_allocation(void *allocation)
{
    if (allocation != 0) {
        release_pool_block(allocation);
    }
}

/* Target 0x001D3FC0; this is a separate target wrapper with the same observed
 * null-guarded pool-release behavior. */
void release_character_component_allocation(void *allocation)
{
    if (allocation != 0) {
        release_pool_block(allocation);
    }
}

/* Target 0x001D4620. The packed component lists are released in target order:
 * cloth entries, file-resource records, base component allocations, container. */
void release_character_component_container(void *container);

