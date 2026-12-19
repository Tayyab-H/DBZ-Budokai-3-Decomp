#ifndef DBZ3_CHARACTER_COMPONENT_RESOURCES_H
#define DBZ3_CHARACTER_COMPONENT_RESOURCES_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterResourceBufferRecord {
    void *motion_object;             /* +0x00, installed at runtime */
    void *buffer;
    int32_t factory_record_count;     /* +0x08 */
    const void *source_record;
    uint8_t opaque_10[0x1c];
    int8_t source_count_00;
    int8_t source_count_01;
    int8_t source_count_02;
    uint8_t opaque_2f[0x0d];
    uint32_t opaque_3c;
    uint8_t opaque_40;
    uint8_t opaque_41[0x5f];
    uint8_t buffer_storage[0x1300];
} CharacterResourceBufferRecord;

typedef struct CharacterFileResourceRecord {
    void *descriptor_storage;
    uint8_t opaque_04[0x08];
    const void *source_record;
    void *motion_object;             /* +0x10 */
    int32_t motion_factory_index;     /* +0x14, initialized to -1 */
    void *secondary_resource_1;       /* +0x18 */
    const void *file_record;          /* +0x1C, supplied by the parent */
    void *payload_or_release_gate;    /* +0x20, selects request/work-ref release */
    void *descriptor_source;          /* +0x24 */
    void *request_or_work_reference;  /* +0x28, changes during initialization */
    void *queued_request_alias;       /* +0x2C, observed before runtime setup */
} CharacterFileResourceRecord;

typedef char MWCC_layout_check_1[(sizeof(CharacterResourceBufferRecord) == 0x13a0) ? 1 : -1];
typedef char MWCC_layout_check_2[(offsetof(CharacterResourceBufferRecord, buffer) == 0x04) ? 1 : -1];
typedef char MWCC_layout_check_13[(offsetof(CharacterResourceBufferRecord, motion_object) == 0x00) ? 1 : -1];
typedef char MWCC_layout_check_14[(offsetof(CharacterResourceBufferRecord, factory_record_count) == 0x08) ? 1 : -1];
typedef char MWCC_layout_check_3[(offsetof(CharacterResourceBufferRecord, source_record) == 0x0c) ? 1 : -1];
typedef char MWCC_layout_check_4[(offsetof(CharacterResourceBufferRecord, source_count_00) == 0x2c) ? 1 : -1];
typedef char MWCC_layout_check_5[(offsetof(CharacterResourceBufferRecord, opaque_3c) == 0x3c) ? 1 : -1];
typedef char MWCC_layout_check_6[(offsetof(CharacterResourceBufferRecord, buffer_storage) == 0xa0) ? 1 : -1];
typedef char MWCC_layout_check_7[(sizeof(CharacterFileResourceRecord) == 0x30) ? 1 : -1];
typedef char MWCC_layout_check_8[(offsetof(CharacterFileResourceRecord, descriptor_storage) == 0x00) ? 1 : -1];
typedef char MWCC_layout_check_9[(offsetof(CharacterFileResourceRecord, source_record) == 0x0c) ? 1 : -1];
typedef char MWCC_layout_check_10[(offsetof(CharacterFileResourceRecord, motion_object) == 0x10) ? 1 : -1];
typedef char MWCC_layout_check_11[(offsetof(CharacterFileResourceRecord, motion_factory_index) == 0x14) ? 1 : -1];
typedef char MWCC_layout_check_12[(offsetof(CharacterFileResourceRecord, payload_or_release_gate) == 0x20) ? 1 : -1];
typedef char MWCC_layout_check_15[(offsetof(CharacterFileResourceRecord, descriptor_source) == 0x24) ? 1 : -1];
typedef char MWCC_layout_check_16[(offsetof(CharacterFileResourceRecord, request_or_work_reference) == 0x28) ? 1 : -1];
typedef char MWCC_layout_check_17[(offsetof(CharacterFileResourceRecord, queued_request_alias) == 0x2c) ? 1 : -1];

CharacterResourceBufferRecord *create_character_resource_buffer(
    const void *source_record);
void initialize_character_resource_buffer(
    CharacterResourceBufferRecord *record,
    void *motion_object);
void refresh_character_resource_buffer_transforms(
    CharacterResourceBufferRecord *record);
CharacterFileResourceRecord *create_character_file_resource_record(
    const void *source_record);
void initialize_character_file_resource_record(
    CharacterFileResourceRecord *record,
    void *motion_object,
    const void *file_record);
int32_t is_character_file_resource_ready(
    const CharacterFileResourceRecord *record);

#endif
