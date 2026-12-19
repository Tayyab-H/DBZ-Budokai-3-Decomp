#include "character_auxiliary_resources.h"
#include "character_component_resources.h"
#include "character_model_resource.h"
#include "character_resource_cache.h"
#include "character_resource_context.h"

/* Target 0x001D4160. Placeholder readiness hook; it always returns true. */
int32_t character_resource_buffer_is_ready(const void *buffer)
{
    return 1;
}

/* Target 0x001D0F80. A queued file record is ready when absent or status 3. */
int32_t is_character_file_resource_ready(
    const CharacterFileResourceRecord *record);


/* Target 0x001D2B30. Placeholder readiness hook; it always returns true. */
int32_t character_cloth_component_is_ready(const void *component)
{
    return 1;
}

/* Target 0x001D4850. Checks each counted buffer, file record, and cloth item. */
int32_t are_character_auxiliary_resources_ready(
    const CharacterAuxiliaryResourceSet *set);


/* Target 0x001C9A70. Combines model-file and auxiliary-set readiness. */
int32_t is_character_model_resource_ready(
    const CharacterModelResource *resource);


/* Target 0x001CAA30. A missing selected view imposes no readiness wait. */
int32_t is_character_resource_context_ready(
    const CharacterResourceContext *context);

