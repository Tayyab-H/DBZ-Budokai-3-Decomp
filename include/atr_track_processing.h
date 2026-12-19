#ifndef DBZB3_ATR_TRACK_PROCESSING_H
#define DBZB3_ATR_TRACK_PROCESSING_H

#include <stdint.h>

#include "render_data_context.h"

typedef union AtrEffectVector {
    uint32_t word[4];
    float component[4];
} AtrEffectVector;

typedef struct AtrTrackRequest {
    uint32_t pointer_override_00;
    uint32_t pointer_override_04;
    uint32_t pointer_override_08;
    uint32_t pointer_override_0c;
    uint32_t owner_context_address_10;
    float scale_14;
    uint32_t selector_18;
    uint32_t selector_1c;
    uint32_t parameter_word_20;
    uint32_t parameter_word_24;
    int16_t lookup_selector_28;
    int16_t resource_table_index_2a;
    uint16_t flags_2c;
    uint16_t effect_selector_2e;
} AtrTrackRequest;

typedef struct AtrTrackRecord {
    uint8_t unknown_00_to_1f[0x20];
    uint32_t pointer_word_20;
    uint32_t pointer_word_24;
    const AtrEffectVector *vector_pointer_28;
    const AtrEffectVector *vector_pointer_2c;
    float gate_float_30;
    uint8_t unknown_34_to_3f[0x0c];
    int32_t effect_variant_index_40;
    uint8_t unknown_44_to_5b[0x18];
    int32_t effect_scale_5c;
    uint32_t parameter_word_60;
    uint32_t parameter_word_64;
    uint32_t selector_index_68;
    uint32_t selector_index_6c;
    uint8_t unknown_70_to_77[8];
    int32_t effect_configuration_index_78;
    uint8_t unknown_7c_to_83[8];
    int16_t effect_kind_84;
    uint8_t unknown_86_to_af[0x2a];
} AtrTrackRecord;

typedef struct AtrResourceHeader {
    char tag[4];
    uint32_t unknown_04;
    int32_t record_count_08;
    uint32_t records_offset_0c;
} AtrResourceHeader;

/*
 * Symbolic globals whose addresses are controlled by the target linker map:
 * g_render_data_base is the pointer word at 0x00470570; the ATR pointer table
 * begins at 0x005bd154; the four-byte #ATR tag is at 0x0046ef90.
 */
extern uint32_t g_atr_resource_pointer_table[];
extern const char g_atr_resource_tag[5];

void configure_atr_track_pointer_words(AtrTrackRecord *record,
                                        const AtrTrackRequest *request);
void process_atr_track_records(const AtrTrackRequest *request);

#endif
