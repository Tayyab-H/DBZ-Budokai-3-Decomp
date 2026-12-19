#include "character_audio_resource_request.h"
#include "audio_routes.h"
#include "render_data_context.h"
#include <stdint.h>
extern int32_t next_default_context_random31(void);
extern uint8_t *D_00470570;
extern const int32_t D_00469D10[];

int32_t select_character_audio_variant_and_request(int32_t variant_index, int32_t requested_selection)
{
    uint8_t *base = D_00470570;
    CharacterAudioResourceRequestRecord *record = (CharacterAudioResourceRequestRecord *)(base + 0x664);
    const int32_t *row;
    int32_t resource;
    int32_t mode;
    if (variant_index < 0 || variant_index >= 14)
        return -1;
    mode = *(int16_t *)(base + 0x7e2);
    row = D_00469D10 + mode * 56 + variant_index * 4;
    if (row[0] <= 0)
        return -1;
    if (requested_selection >= row[0])
        requested_selection = row[0] - 1;
    else if (requested_selection <= -1)
        requested_selection = (int32_t)next_default_context_random31() % row[0];
    resource = row[requested_selection + 1];
    if (resource != -1) {
        record->flags_10 |= 2;
        *(int32_t *)((uint8_t *)record + 0x14) = resource;
        record->resource_state_08 = request_audio_resource_on_route(-1, resource | 0x20000, 0);
        set_audio_route_state(record->resource_state_08, 1);
        record->transition_state_0c = 2;
    }
    if (record->transition_state_0c == 2 || record->transition_state_0c == 1) {
        set_audio_route_state(record->resource_state_08, 0);
        record->transition_state_0c = 3;
    }
    record->route_gain_factor_00 = 1.0f;
    if (record->resource_state_08 >= 0 && record->resource_state_08 < 5)
        set_audio_route_gain(record->route_gain_factor_00 * record->route_gain_multiplier_04, record->resource_state_08);
    return requested_selection;
}
