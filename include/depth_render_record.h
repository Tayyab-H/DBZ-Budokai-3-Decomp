#ifndef DBZ3_DEPTH_RENDER_RECORD_H
#define DBZ3_DEPTH_RENDER_RECORD_H

#include <stdint.h>

/*
 * Observed record written by 0x00139100. Most names intentionally describe
 * source addresses or offsets rather than guessing the renderer's semantics.
 */
typedef struct DepthRenderRecord {
    uint32_t sentinel_00;
    uint32_t translation_header_04;
    uint32_t relocated_resource_base_08;
    uint32_t resource_item_address_0c;
    uint32_t opaque_10;
    uint32_t state_mask_14;
    uint32_t complement_mask_18;
    uint32_t context_flags_1c;
    float mode_value_20;
    float render_value_24;
    float render_value_28;
    float render_value_2c;
    float render_value_30;
    float render_value_34;
    uint32_t render_value_38;
    uint32_t render_value_3c;
    uint32_t render_value_40;
    uint32_t opaque_44;
    uint32_t opaque_48;
    uint32_t render_value_4c;
    uint32_t render_value_50;
    uint32_t opaque_54;
    uint64_t render_pair_58;
    uint64_t render_pair_60;
    uint32_t opaque_68_6c[2];
    uint32_t render_vector_70[4];
    uint32_t matrix_snapshot_80[0x78];
    uint32_t callback_data_260[4];
} DepthRenderRecord;

/* The cursor advances by 0x270 bytes for each record. */
typedef char DepthRenderRecord_must_be_0x270_bytes[
    (sizeof(DepthRenderRecord) == 0x270u) ? 1 : -1];

void append_depth_render_record(float depth_parameter,
                                const void *resource_item);
void initialize_depth_render_record_auxiliary_state(DepthRenderRecord *record);

#endif
