#ifndef DBZB3_SHOT_RESOURCE_HANDLERS_H
#define DBZB3_SHOT_RESOURCE_HANDLERS_H

#include <stddef.h>
#include <stdint.h>

typedef struct ShotResourceVector4 {
    float lane[4];
} ShotResourceVector4;

typedef struct ShotResourceRequest {
    const ShotResourceVector4 *source_vector;
    ShotResourceVector4 *direction;
    void *render_context;
} ShotResourceRequest;

typedef struct ShotResourceMessage {
    ShotResourceVector4 output_vector_00;
    ShotResourceVector4 source_vector;
    uint8_t reserved_20[0x10];
    ShotResourceVector4 direction_30;
    ShotResourceVector4 basis_quaternion;
    uint16_t kind_50;
    int16_t operation_52;
    int16_t mode_54;
    uint16_t enabled_56;
    int16_t direction_mode_58;
    uint8_t reserved_5a[0x12];
    void *render_context;
    uint16_t mode_70;
    uint16_t reserved_72;
    uint32_t flags_74;
    uint32_t mode_78;
    uint32_t record_7c;
    uint8_t reserved_80[0x0c];
    uint32_t state_8c;
    uint16_t state_90;
    uint8_t reserved_92[2];
    uint16_t category_94;
    uint16_t category_96;
    uint16_t category_98;
    uint8_t reserved_9a[6];
    uint16_t subtype_a0;
    uint16_t subtype_a2;
    uint16_t subtype_a4;
    uint8_t reserved_a6[0x0a];
} ShotResourceMessage;

typedef void (*ShotResourceOperationCallback)(ShotResourceMessage *message);

extern ShotResourceOperationCallback
    g_shot_resource_operation_callbacks_004699a0[11];

typedef char ShotResourceRequest_size_is_0x0c[
    (sizeof(ShotResourceRequest) == 0x0c) ? 1 : -1];
typedef char ShotResourceMessage_size_is_0xb0[
    (sizeof(ShotResourceMessage) == 0xb0) ? 1 : -1];
typedef char ShotResourceMessage_operation_offset_is_0x52[
    (offsetof(ShotResourceMessage, operation_52) == 0x52) ? 1 : -1];
typedef char ShotResourceMessage_direction_offset_is_0x30[
    (offsetof(ShotResourceMessage, direction_30) == 0x30) ? 1 : -1];
typedef char ShotResourceMessage_direction_mode_offset_is_0x58[
    (offsetof(ShotResourceMessage, direction_mode_58) == 0x58) ? 1 : -1];
typedef char ShotResourceMessage_context_offset_is_0x6c[
    (offsetof(ShotResourceMessage, render_context) == 0x6c) ? 1 : -1];
typedef char ShotResourceMessage_flags_offset_is_0x74[
    (offsetof(ShotResourceMessage, flags_74) == 0x74) ? 1 : -1];
typedef char ShotResourceMessage_subtype_offset_is_0xa2[
    (offsetof(ShotResourceMessage, subtype_a2) == 0xa2) ? 1 : -1];

void dispatch_character_shot_resource_variant_3(
    const ShotResourceRequest *request);
void dispatch_character_shot_resource_variant_4(
    const ShotResourceRequest *request);
void dispatch_character_shot_resource_operation(
    int operation, ShotResourceMessage *message);
void prepare_shot_resource_message(ShotResourceMessage *message);

#endif
