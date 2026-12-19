/* Behavior reconstruction of the route-aware resource request at 0x0012D790. */
#include "audio_routes.h"
#include "adxt_start.h"

extern int32_t FUN_0015e7b0(uint32_t audio_object);
extern AudioRouteRecord *D_0047020C;
extern int8_t *D_00470214;
extern int32_t D_0047021C;

/* 0x0012D650: select an eligible route and start the supplied path on it. */
int start_audio_file_name_on_route(int route_index, const char *file_name, int32_t fallback_route)
{
  AudioRouteRecord *record;
  if (route_index == (-1))
  {
    route_index = find_enabled_audio_route_in_state_0_or_5();
    if (route_index == (-1))
    {
      route_index = fallback_route;
      if (route_index == -1)
      {
        return -1;
      }
      if (route_index == (-3))
      {
        if (D_0047021C == 0)
        {
          return -1;
        }
        route_index = *D_00470214;
      }
    }
    record = &D_0047020C[route_index];
  }
  else
  {
    record = &D_0047020C[route_index];
    record->last_reported_state = FUN_0015e7b0(record->audio_object);
    if (((record->last_reported_state != 0) && (record->last_reported_state != 5)) && (fallback_route == -1))
    {
      return -1;
    }
  }
  ADXT_StartFname((ADXT) ((uintptr_t) record->audio_object), file_name);
  move_audio_route_to_order_tail(route_index);
  return route_index;
}





