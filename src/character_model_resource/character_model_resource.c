#include "character_model_resource.h"
#include "character_auxiliary_resources.h"
#include "character_component_lifecycle.h"
#include "format_dispatch_registry.h"

#include "resource_mapping.h"
#include "resource_translation_context.h"
#include "motion_object.h"

#include <string.h>

extern void *allocate_pool_block(uint32_t byte_count, int allocation_class,
                                 const char *source_file, uint32_t line);
extern void *queue_file_read_by_id(uint32_t file_id, void *destination,
                                   int work_option);
extern void release_file_request(void *request, int release_option);
extern void release_file_work_reference(void *work_reference);
extern void release_pool_block(void *allocation);
extern const char *const g_character_model_secondary_motion_names[];
#define CHARACTER_MODEL_ROW_STRIDE 0x60u
#define CHARACTER_MODEL_BASE_INDEX_TABLE ((uintptr_t)0x00447452u)
#define CHARACTER_MODEL_SCALE_TABLE ((uintptr_t)0x00447445u)
#define CHARACTER_MODEL_ENTRY_TABLE ((uintptr_t)0x00447448u)
#define CHARACTER_MODEL_KIND_TABLE ((uintptr_t)0x00447450u)
#define CHARACTER_MODEL_ALLOC_SOURCE \
    ((const char *)(uintptr_t)0x00469040u)

/* Target 0x001C9AF0; allocation tag char_body.c:0xAF. The row tables select
 * a cache entry. A record is reused by selector or created with separately
 * aligned descriptor and motion areas; asynchronous setup is handled below. */
CharacterModelResource *get_or_allocate_character_model_resource(
    int32_t source_row, int32_t source_mode_entry,
    int32_t configuration_value, int32_t selector);


/* Target 0x001C9840. Drop a retained model resource and unlink it at zero. */
void release_character_model_resource(CharacterModelResource *resource);


/* Target 0x001C9D90. Map the model record's nine secondary factory names. */
void map_character_model_secondary_motion_names(
    int16_t *destination_indices, const void *motion_object)
{
    map_motion_factory_names_to_indices(destination_indices, 9, motion_object,
        g_character_model_secondary_motion_names);
}

/* Target 0x001C9910. Consume the model request and initialize its motion view. */
void initialize_character_model_resource(CharacterModelResource *resource);


/* Target 0x001C9DB0. Transfer the nine paired secondary matrix records.
 * Skip negative indices; each valid pair copies one 0x80-byte record. The EE
 * copies the first four qwords with LQ/SQ, then transfers the remaining words
 * through FPU registers. Preserve its branch-delay operations below. */
asm void transfer_character_model_motion_matrices(
    const CharacterMotionMatrixBinding *binding,
    const CharacterModelResource *model_resource,
    int32_t model_to_binding);


