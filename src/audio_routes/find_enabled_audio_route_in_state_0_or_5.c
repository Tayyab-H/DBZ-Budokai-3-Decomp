/*
 * Behavior reconstruction of the shared audio-route gain and state helpers
 * at 0x0012DB00, 0x0012DC30, 0x0012DC60, 0x0012DD20, and 0x0012DDD0.
 *
 * The gain path maps the scaled linear gain through 200*log10(gain), with
 * -999 for values at or below 0.0001, then updates one route or every route.
 * The route helper calls ADXT_SetOutVol at 0x0015F078, which adds a
 * state-gated nested-record offset before 0x0016D5E0 clamps the resulting
 * level to [-999, 0]. The five helpers remain uncompiled and unmatched;
 * owner provenance and several route-state meanings are open.
 */
#include <stdint.h>

#include "audio_routes.h"

extern int32_t FUN_0015e7b0(uint32_t audio_object);
extern void FUN_0015f858(uint32_t audio_object, char state);
extern void FUN_0015e6f0(uint32_t audio_object);

/*
 * The EE ABI places the float in f12 and the integer route selector in a0.
 * The instruction sequence is retained because log approximation and
 * CVT.W.S rounding are part of the observed behavior. Route -1 means all.
 */
asm void set_audio_route_gain(float gain, int route_index);


/* 0x0012DC30: the second argument is forwarded in a1 to 0x0015F858. */
void set_audio_route_state(int route_index, char state);


/*
 * Query one route, or all routes when route_index is -1. Each query refreshes
 * the cached state at record offset +4. The function returns 1 only if every
 * selected route reports state 3; the significance of state 3 is unresolved.
 */
int audio_routes_all_report_state_3(int route_index);


/*
 * Scan enabled routes in table order and return the first whose refreshed
 * state is 0 or 5. Return -1 if no qualifying route is found.
 */
extern AudioRouteRecord *D_0047020C;
extern signed char D_00470204;
extern signed char *D_00470218;

int find_enabled_audio_route_in_state_0_or_5(void)
{
  int i;
  volatile AudioRouteRecord *record;
  for (i = 0, record = D_0047020C; i < D_00470204; ++i, ++record)
  {
    if (D_00470218[i] != 0)
    {
      record->last_reported_state = FUN_0015e7b0(record->audio_object);
      if (record->last_reported_state == 0 || record->last_reported_state == 5)
        return i;
    }
  }
  return -1;
}



/*
 * If an enabled route is not already last, find its entry in the byte order
 * list, shift following entries left, and append this route at the tail.
 */
void move_audio_route_to_order_tail(int route_index);


extern void cleanup_audio_route(AudioRouteRecord *record);


/* Selector -1 cleans every route; other values select one table entry. */
void cleanup_audio_routes(int route_index);

