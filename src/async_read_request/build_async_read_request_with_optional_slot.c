#include "async_read_request.h"

#include <string.h>

/* Target 0x0021AE10. */
void build_async_read_request_and_advance_slot(
    const AsyncReadRequestSource *source);


/* Target 0x0021AEE0. The mode field remains zero from memset in the observed
 * code, so its guarded counter/slot updates do not run in this reconstruction. */
void build_async_read_request_with_optional_slot(const AsyncReadRequestSource *source)
{
  AsyncReadRequest request;
  AsyncReadRuntimeConfig *config;
  memset(&request, 0, sizeof(request));
  config = g_async_read_runtime_config_pointer_0046fdf8;
  request.source_34 = source->source_0c;
  request.source_30 = source->source_08;
  request.selected_profile_48 = (uint32_t) ((uintptr_t) (((uint8_t *) config) + (*(const int32_t *) (source->source_08 + 0x1350u)) * 0x30));
  request.source_38 = source->source_10;
  request.option_54 = 0;
  request.option_56 = 8;
  if (request.optional_mode_52 == 1)
  {
    request.ring_slot_58 = (uint16_t) config->ring_index_60;
  }
  dispatch_async_read_request_through_manager(&request);
  if (request.optional_mode_52 == 1)
  {
    int32_t *ring;
    g_async_read_runtime_config_pointer_0046fdf8->sequence_count_6c++;
    g_async_read_runtime_config_pointer_0046fdf8->ring_index_60++;
    ring = (int32_t *) &g_async_read_runtime_config_pointer_0046fdf8->ring_index_60;
    if (*ring >= 0x10)
    {
      *ring = 0;
    }
  }
}








