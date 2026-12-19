#ifndef DBZB3_ASYNC_READ_REQUEST_H
#define DBZB3_ASYNC_READ_REQUEST_H

#include <stddef.h>
#include <stdint.h>

#include "async_read_runtime_config.h"

/* Stack record passed to FUN_0021AA50. Several leading vector fields are
 * cleared and copied but their meaning is not established yet. */
typedef struct AsyncReadRequest {
    uint32_t vector_payload_00[12];
    uint32_t source_30;
    uint32_t source_34;
    uint32_t source_38;
    uint32_t unknown_3c[3];
    uint32_t selected_profile_48;
    uint32_t unknown_4c;
    uint16_t unknown_50;
    int16_t optional_mode_52;
    uint16_t option_54;
    uint16_t option_56;
    uint16_t ring_slot_58;
    uint8_t unknown_5a_to_5f[6];
} AsyncReadRequest;

typedef struct AsyncReadRequestSource {
    uint32_t unknown_00[2];
    uint32_t source_08;
    uint32_t source_0c;
    uint32_t source_10;
} AsyncReadRequestSource;

typedef char AsyncReadRequest_size_is_0x60[
    (sizeof(AsyncReadRequest) == 0x60u) ? 1 : -1];
typedef char AsyncReadRequest_source_offset_is_0x30[
    (offsetof(AsyncReadRequest, source_30) == 0x30u) ? 1 : -1];
typedef char AsyncReadRequest_profile_offset_is_0x48[
    (offsetof(AsyncReadRequest, selected_profile_48) == 0x48u) ? 1 : -1];
typedef char AsyncReadRequest_mode_offset_is_0x52[
    (offsetof(AsyncReadRequest, optional_mode_52) == 0x52u) ? 1 : -1];
typedef char AsyncReadRequest_slot_offset_is_0x58[
    (offsetof(AsyncReadRequest, ring_slot_58) == 0x58u) ? 1 : -1];
typedef char AsyncReadRequestSource_source_offset_is_0x08[
    (offsetof(AsyncReadRequestSource, source_08) == 0x08u) ? 1 : -1];

void build_async_read_request_and_advance_slot(
    const AsyncReadRequestSource *source);
void build_async_read_request_with_optional_slot(
    const AsyncReadRequestSource *source);
void dispatch_async_read_request_through_manager(AsyncReadRequest *request);

#endif
