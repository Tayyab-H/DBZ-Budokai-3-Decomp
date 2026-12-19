#include "async_read_request.h"

#include <string.h>

void build_async_read_request_and_advance_slot(const AsyncReadRequestSource *source)
{
  AsyncReadRequest request;
  AsyncReadRuntimeConfig *cfg;
  uint32_t *p;
  g_async_read_runtime_config_pointer_0046fdf8->sequence_count_6c++;
  memset(&request, 0, sizeof(request));
  request.source_34 = source->source_0c;
  cfg = g_async_read_runtime_config_pointer_0046fdf8;
  request.source_30 = source->source_08;
  *(uintptr_t *)((uint8_t *)&request + 0x48) = (uintptr_t)cfg + *(const int32_t *)((uintptr_t)source->source_08 + 0x1350u) * 0x30;
  request.source_38 = source->source_10;
  request.optional_mode_52 = 1;
  request.option_56 = 8;
  request.option_54 = 0;
  request.ring_slot_58 = (uint16_t)cfg->ring_index_60;
  dispatch_async_read_request_through_manager(&request);
  g_async_read_runtime_config_pointer_0046fdf8->ring_index_60++;
  p = &g_async_read_runtime_config_pointer_0046fdf8->ring_index_60;
  if ((int32_t)*p >= 16)
  {
    *p = 0;
  }
}

void build_async_read_request_with_optional_slot(
    const AsyncReadRequestSource *source);
