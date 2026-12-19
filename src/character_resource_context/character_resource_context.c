#include "character_resource_context.h"
#include "character_resource_cache.h"
#include "character_model_resource.h"
#include "motion_object.h"
#include "resource_mapping.h"

#include "character_light_transform.h"

#include <string.h>

extern void *allocate_pool_block(uint32_t size, int allocation_class,
                                 const char *source_file, uint32_t line);
extern void release_pool_block(void *allocation);
#define CHARACTER_TABLE_ENTRIES ((uintptr_t)0x00447440u)

/*
 * Target 0x001CAAB0. Build the context consumed by the character resource
 * path, then optionally attach the character-light owner. The table entry and
 * +0x20 selected view are working labels; their broader meanings remain open.
 */
CharacterResourceContext *create_character_resource_context(
    int32_t source_row, int32_t source_mode_entry, int32_t configuration_value,
    int32_t selector_index, int32_t create_light_owner);


/* Target 0x001CA8A0. Release the owned records and then the context block. */
void release_character_resource_context(CharacterResourceContext *context)
{
    if (context == 0) {
        return;
    }

    release_character_light_transform_owner(context->owner_out);
    release_character_resource_cache(
        (CharacterResourceCacheRecord *)context->resource_b);
    release_character_model_resource(
        (CharacterModelResource *)context->resource_a);
    release_pool_block(context);
}

/* Target 0x001CA8F0. Complete both cached resources and finalize the view. */
void complete_character_resource_context(CharacterResourceContext *context);


