#ifndef DBZB3_ASYNC_READ_MANAGER_H
#define DBZB3_ASYNC_READ_MANAGER_H

#include <stddef.h>
#include <stdint.h>

#include "async_read_request.h"

typedef void (*AsyncReadDispatchFunction)(AsyncReadRequest *request);
typedef int32_t (*AsyncReadUpdateDispatchFunction)(
    AsyncReadRequest *request);

typedef struct AsyncReadManagerRecord {
    uint32_t unknown_00[2];
    uint32_t update_callback_08;
    uint32_t cleanup_callback_0c;
    uint32_t unknown_10[2];
    float initial_scale_18;
    uint32_t unknown_1c;
    AsyncReadRequest request_20;
} AsyncReadManagerRecord;

typedef char AsyncReadManagerRecord_size_is_0x80[
    (sizeof(AsyncReadManagerRecord) == 0x80u) ? 1 : -1];
typedef char AsyncReadManagerRecord_update_callback_offset_is_0x08[
    (offsetof(AsyncReadManagerRecord, update_callback_08) == 0x08u) ? 1 : -1];
typedef char AsyncReadManagerRecord_scale_offset_is_0x18[
    (offsetof(AsyncReadManagerRecord, initial_scale_18) == 0x18u) ? 1 : -1];
typedef char AsyncReadManagerRecord_request_offset_is_0x20[
    (offsetof(AsyncReadManagerRecord, request_20) == 0x20u) ? 1 : -1];

extern AsyncReadUpdateDispatchFunction
    g_async_read_update_dispatch_table_0046fde8[2];

void dispatch_async_read_request_through_manager(
    AsyncReadRequest *request);
void dispatch_async_read_cleanup_callback_mode(void *manager);
void dispatch_async_read_tcb_frame_callback(void *task);
void async_read_manager_update_callback(void *manager);
void retire_async_read_manager_record(void *manager);

#endif
