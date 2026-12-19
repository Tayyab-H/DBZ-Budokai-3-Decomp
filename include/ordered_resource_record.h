#ifndef DBZ3_ORDERED_RESOURCE_RECORD_H
#define DBZ3_ORDERED_RESOURCE_RECORD_H

#include <stddef.h>
#include <stdint.h>

/* Address names stay centralized until the incremental linker maps target
 * globals to linker-controlled symbols. */
#ifndef DBZ3_ADDR_ORDERED_RESOURCE_RECORD_POOL_INDEX
#define DBZ3_ADDR_ORDERED_RESOURCE_RECORD_POOL_INDEX 0x00470650u
#endif
#ifndef DBZ3_ADDR_ORDERED_RESOURCE_RECORD_POOL_POINTERS
#define DBZ3_ADDR_ORDERED_RESOURCE_RECORD_POOL_POINTERS 0x0051FA40u
#endif
#ifndef DBZ3_ADDR_ORDERED_RESOURCE_RECORD_LIST_HEAD
#define DBZ3_ADDR_ORDERED_RESOURCE_RECORD_LIST_HEAD 0x00568440u
#endif
#ifndef DBZ3_ADDR_ORDERED_RESOURCE_RECORD_LIST_SENTINEL
#define DBZ3_ADDR_ORDERED_RESOURCE_RECORD_LIST_SENTINEL 0x00568480u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_RECORD_POOL_INDEX
#define DBZ3_ADDR_DESCRIPTOR_RECORD_POOL_INDEX 0x00470660u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_RECORD_POOL_POINTERS
#define DBZ3_ADDR_DESCRIPTOR_RECORD_POOL_POINTERS 0x00526040u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_RECORD_RETURN_INDEX
#define DBZ3_ADDR_DESCRIPTOR_RECORD_RETURN_INDEX 0x00470664u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_COMPONENT_POOL_INDEX
#define DBZ3_ADDR_DESCRIPTOR_COMPONENT_POOL_INDEX 0x00470658u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_COMPONENT_POOL_POINTERS
#define DBZ3_ADDR_DESCRIPTOR_COMPONENT_POOL_POINTERS 0x00520C40u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_LINK_POOL_INDEX
#define DBZ3_ADDR_DESCRIPTOR_LINK_POOL_INDEX 0x00470668u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_LINK_POOL_POINTERS
#define DBZ3_ADDR_DESCRIPTOR_LINK_POOL_POINTERS 0x00526440u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_KIND_0X20000_CALLBACKS
#define DBZ3_ADDR_DESCRIPTOR_KIND_0X20000_CALLBACKS 0x0044B860u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_KIND_0X10000_CALLBACKS
#define DBZ3_ADDR_DESCRIPTOR_KIND_0X10000_CALLBACKS 0x0044B7F0u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_PROCESSING_ENABLED
#define DBZ3_ADDR_DESCRIPTOR_PROCESSING_ENABLED 0x0051D9A4u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_FRAME_DELTA
#define DBZ3_ADDR_DESCRIPTOR_FRAME_DELTA 0x0051D9A8u
#endif
#ifndef DBZ3_ADDR_DESCRIPTOR_FRAME_DELTA_SCALED
#define DBZ3_ADDR_DESCRIPTOR_FRAME_DELTA_SCALED 0x0051D9ACu
#endif

/* Shared frame-step values initialized by the video/display mode switch. */
extern volatile float descriptor_frame_delta_0051D9A8;
extern volatile float descriptor_frame_delta_scaled_0051D9AC;

typedef struct OrderedResourceRecord {
    struct OrderedResourceRecord *next_00;
    struct OrderedResourceRecord *previous_04;
    uint32_t flags_08;
    int32_t sort_key_0c;
    uint8_t opaque_10_2f[0x20];
    uint32_t descriptor_component_head_30;
    uint32_t descriptor_component_tail_34;
    int32_t descriptor_component_count_38;
    uint32_t opaque_3c;
} OrderedResourceRecord;

typedef struct OrderedResourceDescriptor {
    uint8_t opaque_00_03[4];
    uint32_t kind_flags_04;
    uint32_t config_flags_08;
    uint8_t opaque_0c_23[0x18];
    struct OrderedResourceDescriptor *children_24;
    struct OrderedResourceDescriptor *next_28;
    uint8_t opaque_2c_2f[4];
    float local_position_offset_30[4];
    float velocity_source_40[4];
    float lifetime_limit_50;
    float lifetime_54;
    float velocity_scale_58;
    float size_base_5c;
    float size_randomness_60;
    float aspect_ratio_64;
    float size_scale_68;
    float size_scale_target_6c;
    uint8_t opaque_70_7f[0x10];
    float initial_colour_80[4];
    uint8_t opaque_90_a7[0x18];
    float uv_rectangle_a8[4];
    float uv_scroll_u_b8;
    float uv_scroll_v_bc;
    uint8_t opaque_c0_c3[4];
    uint32_t animation_frame_count_c4;
    uint8_t opaque_c8_cb[4];
} OrderedResourceDescriptor;

/* The first offset in the root points to the descriptor chain. */
typedef struct OrderedResourceDescriptorRoot {
    uint8_t opaque_00_0b[0x0c];
    int32_t descriptor_chain_offset_0c;
} OrderedResourceDescriptorRoot;

typedef struct DescriptorProcessingRecord {
    uint32_t opaque_00;
    uint32_t opaque_04;
    uint32_t flags_08;
    uint32_t opaque_0c;
    void *owner_10;
    OrderedResourceDescriptor *descriptor_14;
    uint32_t opaque_18;
    void *nested_record_1c;
    void *link_node_20;
    uint32_t opaque_24;
    uint32_t component_list_anchor_28;
    uint32_t opaque_2c;
    uint32_t component_list_head_30;
    uint32_t component_list_tail_34;
    int32_t component_list_count_38;
    uint32_t link_list_anchor_3c;
    uint32_t opaque_40;
    uint32_t link_list_head_44;
    uint32_t link_list_tail_48;
    int32_t link_list_count_4c;
} DescriptorProcessingRecord;

typedef struct DescriptorComponentReference {
    struct DescriptorComponentReference *next;
    struct DescriptorComponentReference *previous;
    DescriptorProcessingRecord *descriptor_record;
} DescriptorComponentReference;

typedef struct DescriptorRuntimeInstance {
    uint32_t next;
    uint32_t previous;
    float lifetime_08;
    uint32_t flags_0c;
    float position_10[4];
    float velocity_20[4];
    float colour_30[4];
    float uv_rectangle_40[4];
    float size_current_x_50;
    float size_current_y_54;
    float size_base_x_58;
    float size_base_y_5c;
    float animation_elapsed_60;
    int32_t animation_frame_index_64;
    float subtype_pair_68_6c[2];
} DescriptorRuntimeInstance;

typedef struct OrderedResourceRegistrationContext {
    OrderedResourceRecord *resource_parent;
    void *output_record_04;
    OrderedResourceDescriptor *descriptor;
    DescriptorRuntimeInstance *output_instance_0c;
    const float *input_vector_10;
    const float *input_vector_14;
    const float *input_vector_18;
    const float *input_vector_1c;
} OrderedResourceRegistrationContext;

typedef char OrderedResourceRecord_size_is_0x40[
    (sizeof(OrderedResourceRecord) == 0x40) ? 1 : -1];
typedef char OrderedResourceDescriptor_next_is_at_0x28[
    (offsetof(OrderedResourceDescriptor, next_28) == 0x28) ? 1 : -1];
typedef char OrderedResourceDescriptor_frame_count_is_at_0xc4[
    (offsetof(OrderedResourceDescriptor, animation_frame_count_c4) == 0xc4)
        ? 1 : -1];
typedef char OrderedResourceRegistrationContext_size_is_0x20[
    (sizeof(OrderedResourceRegistrationContext) == 0x20) ? 1 : -1];
typedef char DescriptorProcessingRecord_size_is_0x50[
    (sizeof(DescriptorProcessingRecord) == 0x50) ? 1 : -1];
typedef char DescriptorComponentReference_size_is_0x0c[
    (sizeof(DescriptorComponentReference) == 0x0c) ? 1 : -1];
typedef char DescriptorRuntimeInstance_prefix_size_is_0x70[
    (sizeof(DescriptorRuntimeInstance) == 0x70) ? 1 : -1];
typedef char DescriptorRuntimeInstance_uv_is_at_0x40[
    (offsetof(DescriptorRuntimeInstance, uv_rectangle_40) == 0x40) ? 1 : -1];
typedef char OrderedResourceRegistrationContext_vector_1c_is_at_0x1c[
    (offsetof(OrderedResourceRegistrationContext, input_vector_1c) == 0x1c)
        ? 1 : -1];

/* Helper bodies at 0x00208A40 and 0x00208BD0 remain unrecovered. The tags in
 * their names are only the exact descriptor high words tested by the caller. */
void *process_ordered_resource_descriptor_kind_0x20000(
    OrderedResourceRegistrationContext *context);
void *process_ordered_resource_descriptor_kind_0x10000(
    OrderedResourceRegistrationContext *context);

/* Targets 0x002083B0 and 0x00208950, which are shared by both descriptor
 * handlers and other callers. */
void append_descriptor_record_to_owner(void *owner,
                                       void *descriptor_record);
void *create_nested_resource_descriptor_record(
    void *owner,
    OrderedResourceDescriptor *descriptor);
void recycle_descriptor_processing_record(
    DescriptorProcessingRecord *record);
void dispatch_descriptor_record_phase_callbacks(OrderedResourceRecord *owner);
void initialize_descriptor_runtime_instance_variant_0(
    OrderedResourceRegistrationContext *context);
int update_descriptor_runtime_instance_variant_0(
    DescriptorProcessingRecord *record);
void attach_nested_descriptor_runtime_instance(
    DescriptorProcessingRecord *parent_record,
    DescriptorRuntimeInstance *parent_instance);

/* Target 0x00209540. Sort key ordering and the +0x38 callback record word
 * semantics are still under investigation. */
OrderedResourceRecord *create_ordered_resource_record_with_children(
    OrderedResourceDescriptorRoot *descriptor_root,
    uint32_t record_flags,
    int32_t sort_key);

/* Target 0x002096D0. This variant receives one descriptor directly; its
 * callback-tag and nested-child semantics are shared with the handler above. */
OrderedResourceRecord *create_ordered_resource_record_for_descriptor(
    OrderedResourceDescriptor *descriptor,
    uint32_t record_flags,
    int32_t sort_key);

#endif
