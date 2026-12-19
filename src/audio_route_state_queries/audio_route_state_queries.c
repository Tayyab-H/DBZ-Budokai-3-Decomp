/* Audio-route state queries at 0x0012D9F0 and 0x0012DA30. */
#include "audio_routes.h"

extern int32_t FUN_0015e7b0(uint32_t audio_object);

/* Refresh and return one route's cached ADXT status. */
int get_audio_route_state(int route_index)
{
    AudioRouteRecord *record = &g_audio_route_table_0047020c[route_index];

    record->last_reported_state = FUN_0015e7b0(record->audio_object);
    return record->last_reported_state;
}

/* Test one route, or every route for selector -1, for ADXT states 0 or 5. */
int audio_routes_all_report_state_0_or_5(int route_index);

