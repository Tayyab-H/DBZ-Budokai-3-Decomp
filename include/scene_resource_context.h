#ifndef DBZ3_SCENE_RESOURCE_CONTEXT_H
#define DBZ3_SCENE_RESOURCE_CONTEXT_H

#include <stdint.h>

typedef struct SceneResourceContext {
    uint8_t opaque_00[0x14];
    uint32_t file_request;
    uint32_t state_18;
    uint32_t relocated_payload;
    uint32_t resource_0;
    uint32_t resource_1;
    uint32_t resource_2;
    uint32_t resource_4;
    uint32_t resource_3;
    uint32_t collection_records;
    uint32_t component_count;
    uint32_t component_records;
} SceneResourceContext;

typedef struct SceneResourceRequestOwner {
    uint8_t opaque_00[0x154];
    int16_t resource_row_index;
} SceneResourceRequestOwner;

typedef struct MddResourceNode {
    uint8_t opaque_00[0x2c];
    int32_t offset_2c_count;
    int32_t offset_30_count;
    uint32_t pointer_34;
    uint32_t child_38;
    uint32_t child_3c;
    uint32_t pointer_40;
    uint32_t pointer_44;
    uint32_t offset_table_48;
    uint32_t offset_table_4c;
} MddResourceNode;

/* Offset-only layouts recovered from the MDD relocator. Field roles are not
 * yet established; these names describe observed offsets and access shapes. */
typedef struct MddResourceBlock {
    uint8_t opaque_00[4];
    int32_t object_count_04;
    int32_t nested_record_count_08;
    int32_t record_20_count_0c;
    int32_t record_30_count_10;
    uint8_t opaque_14[8];
    uint32_t format_offset_1c;
    uint32_t object_offsets_20;
    uint32_t nested_record_offsets_24;
    uint32_t record_table_28;
    uint32_t record_table_2c;
    uint32_t pointer_30;
} MddResourceBlock;

typedef struct MddResourceObject {
    uint8_t opaque_00[0x90];
    int32_t nested_record_count_90;
    int32_t record_20_count_94;
    int32_t record_30_count_98;
    int32_t record_20_count_9c;
    int32_t record_30_count_a0;
    uint32_t format_offset_a4;
    uint32_t nested_record_offsets_a8;
    uint32_t record_table_ac;
    uint32_t record_table_b0;
    uint32_t record_table_b4;
    uint32_t record_table_b8;
    uint32_t node_offset_bc;
    uint32_t pointer_c0;
    uint32_t node_offset_c4;
    uint32_t pointer_c8;
    uint32_t node_offset_cc;
    uint32_t pointer_d0;
    int32_t format_count_d4;
    uint32_t format_offsets_d8;
} MddResourceObject;

typedef struct MddNestedResourceRecord {
    int32_t first_table_count;
    int32_t second_table_count;
    uint32_t format_offset;
    uint32_t first_table_offset;
    uint32_t second_table_offset;
} MddNestedResourceRecord;

/* Target 0x001FA360; returns a pointer to the selected row's word at +4. */
uint32_t *get_scene_resource_file_id_for_row(int32_t row_index);

/* Target 0x001FA3C0; clears request state and queues the selected row's file. */
void *queue_scene_resource_request_for_owner(
    const SceneResourceRequestOwner *owner);

/* Target 0x001FA6A0; rebases an MDD node and recursively follows +0x38/+0x3C. */
void relocate_mdd_resource_node(volatile MddResourceNode *node,
                                const void *image_base);

/* Target 0x001FA810; relocates an MDD block and its observed nested records. */
void relocate_mdd_resource_block(MddResourceBlock *block);

/* Target 0x001F9270; consumes the completed request at context +0x14. */
void prepare_scene_resource_context_from_request(SceneResourceContext *context);

/* Target 0x001FA250; rebuilds the context and active row-resource pointer. */
void initialize_scene_resource_context_for_current_row(void);

/* Target 0x001FA320; releases nested content and clears the 0x40-byte state. */
/* Distinct linker aliases at 0x0051CCE0 preserve the target's separate
 * address materializations across the cleanup call and memset. */
extern SceneResourceContext g_scene_resource_context_release_target;
extern SceneResourceContext g_scene_resource_context_clear_target;

void *clear_scene_resource_context(void);
void release_scene_resource_context_contents(SceneResourceContext *context);
uint32_t process_scene_resource_block_once(void *resource_block);
void relocate_mad_scene_resource_block(void *resource_block);
void dispatch_amb_resource_entries(void *resource_header);

#endif
