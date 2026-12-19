#ifndef DBZB3_SHOT_RESOURCE_DISPATCH_H
#define DBZB3_SHOT_RESOURCE_DISPATCH_H

#include <stddef.h>
#include <stdint.h>

typedef struct ShotResourceDispatchRecordPrefix {
    uint32_t unknown_00[5];
    int16_t selector_14;
    int16_t selector_16;
} ShotResourceDispatchRecordPrefix;

typedef void (*ShotResourceCreateCallback)(
    ShotResourceDispatchRecordPrefix *request);

typedef char ShotResourceDispatchRecordPrefix_selector_14_offset_is_0x14[
    (offsetof(ShotResourceDispatchRecordPrefix, selector_14) == 0x14u) ? 1 : -1];
typedef char ShotResourceDispatchRecordPrefix_selector_16_offset_is_0x16[
    (offsetof(ShotResourceDispatchRecordPrefix, selector_16) == 0x16u) ? 1 : -1];

extern ShotResourceCreateCallback
    g_shot_resource_create_callback_0046a414;

void configure_shot_resource_creation_request(
    ShotResourceDispatchRecordPrefix *request);

#endif
