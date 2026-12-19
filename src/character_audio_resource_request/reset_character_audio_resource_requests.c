#include "character_audio_resource_request.h"
#include "audio_routes.h"
#include "render_data_context.h"
#include <stdint.h>
void reset_character_audio_resource_requests(int32_t reset_all)
{
  int32_t index;
  uint8_t *record;
  uint8_t *base;
  uint8_t *start;
  int32_t route_index;
  index = reset_all ? 0 : 2;
  base = (uint8_t *)g_render_data_base;
  start = base + 0x5c4;
  if (index < 5) {
    record = start + index * 0x20;
    do {
      route_index = *(int32_t *)(record + 8);
      if (route_index >= 0 && route_index < 5) cleanup_audio_routes(route_index);
      route_index = *(int32_t *)(record + 8);
      if (route_index != 0 && route_index != 1) *(int32_t *)(record + 8) = -1;
      *(int32_t *)(record + 0xc) = 0;
      *(int32_t *)(record + 0x10) = 0;
      *(int16_t *)(record + 0x14) = -1;
      *(int16_t *)(record + 0x16) = -1;
      *(int32_t *)(record + 0x18) = 0xbf800000;
      index++;
      record += 0x20;
    } while (index < 5);
  }
  if (reset_all) {
    route_index = *(int32_t *)(base + 0x66c);
    if (route_index >= 0 && route_index < 5) cleanup_audio_routes(route_index);
    route_index = *(int32_t *)(base + 0x66c);
    if (route_index != 0 && route_index != 1) *(int32_t *)(base + 0x66c) = -1;
    *(int32_t *)(base + 0x670) = 0;
    *(int32_t *)(base + 0x674) = 0;
    *(int16_t *)(base + 0x678) = -1;
    *(int16_t *)(base + 0x67a) = -1;
    *(int32_t *)(base + 0x67c) = 0xbf800000;
  }
}
