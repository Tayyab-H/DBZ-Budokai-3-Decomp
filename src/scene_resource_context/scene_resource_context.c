#include "scene_resource_context.h"

#include "resource_translation_context.h"
#include "planet_record_groups.h"
#include "format_dispatch_registry.h"
#include "mta_resource_block.h"

#include <stdint.h>
#include <string.h>

extern void release_file_request(void *request, int release_option);
extern int32_t mw_strncmp(const char *left, const char *right, uint32_t count);
extern void *queue_file_read_by_id(uint32_t file_id, void *destination,
                                   int work_option);

/* Target 0x001FA360. The selected table row is 0x5C bytes. */
uint32_t *get_scene_resource_file_id_for_row(int32_t row_index);


/* Target 0x001FA3C0. The wider request state occupies 0xC0 bytes, although
 * only its initial 0x40-byte scene-resource context is currently typed. */
void *queue_scene_resource_request_for_owner(
    const SceneResourceRequestOwner *owner);


/* Target 0x001FA6A0. Inner table entries are rebased unconditionally, so a
 * zero entry becomes the image base; only the node's pointer fields are null
 * checked. */
void relocate_mdd_resource_node(volatile MddResourceNode *node,
                                const void *image_base_address);


extern void rebase_mdd_fixed_record_table(
    uint32_t image_base, volatile uint32_t *table_offset,
    volatile int32_t *record_count, uint32_t record_stride,
    uint32_t pointer_word_count);


extern void relocate_mdd_nested_resource_record(
    uint32_t image_base, volatile MddNestedResourceRecord *record);


void relocate_mdd_resource_block(MddResourceBlock *block_parameter);


void prepare_scene_resource_context_from_request(SceneResourceContext *context);


void initialize_scene_resource_context_for_current_row(void);


/* Target 0x001FB110. Dispatch the four observed tags and mark a block once
 * processed. The tag-specific payload meanings remain unresolved. */
uint32_t process_scene_resource_block_once(void *resource_block);


/* Target 0x001FA600; relocate the nested offset tables in an MAD block. */
void relocate_mad_scene_resource_block(void *resource_block);


/* Target 0x001FA460. Visit an AMB header and dispatch recognized child tags. */
void dispatch_amb_resource_entries(void *resource_header);


void *clear_scene_resource_context(void)
{
    release_scene_resource_context_contents(
        &g_scene_resource_context_release_target);
    return memset(&g_scene_resource_context_clear_target, 0, 0x40u);
}
