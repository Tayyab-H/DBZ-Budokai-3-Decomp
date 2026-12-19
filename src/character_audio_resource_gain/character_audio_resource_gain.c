#include "audio_routes.h"
#include "character_audio_resource_request.h"

#include <stdint.h>

/* Target 0x00219340. Store the current gain factor and apply the combined
 * per-record gain only when the record selects one of the five audio routes. */
void set_character_audio_resource_gain(
    float gain_factor, CharacterAudioResourceRequestRecord *record)
{
    int32_t route_index;

    record->route_gain_factor_00 = gain_factor;
    route_index = record->resource_state_08;
    if ((route_index >= 0) && (route_index < 5)) {
        set_audio_route_gain(
            record->route_gain_factor_00 * record->route_gain_multiplier_04,
            route_index);
        asm {
            nop
        }
    }
}
